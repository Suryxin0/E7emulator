using System.Buffers.Binary;
using System.Net;
using System.Net.Sockets;
using E7.Server.Gateway;
using K4os.Compression.LZ4;
using MessagePack;

internal static class TcpRequestChecks
{
    public static async Task RunAsync()
    {
        using var timeout = new CancellationTokenSource(TimeSpan.FromSeconds(10));
        var token = timeout.Token;
        var codec = new TcpRequestCodec(Enumerable.Range(0, 256).Select(index => (byte)index).ToArray());
        CheckSuccessPreflight();
        CheckProfileSetterPreflight();
        CheckLoginChainDefaults();
        CheckLoginChainRouting();
        // MessagePack {"x": 1} with seed 254. The mask wraps just before the last length byte.
        byte[] originalRequest = [0x81, 0xa1, 0x78, 0x01];
        byte[] maskedRequest = [254, 254, 255, 4, 0x80, 0xa3, 0x7b, 0x05];
        // MessagePack {"res": "ok"}.
        byte[] expectedResponse = [0x81, 0xa3, (byte)'r', (byte)'e', (byte)'s', 0xa2, (byte)'o', (byte)'k'];

        using var listener = new TcpListener(IPAddress.Loopback, 0);
        listener.Start();
        using var client = new TcpClient();
        await client.ConnectAsync((IPEndPoint)listener.LocalEndpoint, token);
        using var server = await listener.AcceptTcpClientAsync(token);
        using var clientStream = client.GetStream();
        using var serverStream = server.GetStream();

        var readTask = codec.ReadRequestAsync(serverStream, token);
        await clientStream.WriteAsync(maskedRequest.AsMemory(0, 2), token);
        await clientStream.WriteAsync(maskedRequest.AsMemory(2), token);
        var decoded = await readTask;
        if (!decoded.AsSpan().SequenceEqual(originalRequest))
            throw new InvalidDataException("TCPRequest unmask failed.");

        await serverStream.WriteAsync(codec.EncodeResponse(expectedResponse), token);
        var header = new byte[4];
        await clientStream.ReadExactlyAsync(header, token);
        int bodySize = BinaryPrimitives.ReadInt32BigEndian(header);
        if (bodySize <= 8 || bodySize > 64)
            throw new InvalidDataException("Unexpected TCPRequest response envelope.");

        var body = new byte[bodySize];
        await clientStream.ReadExactlyAsync(body, token);
        var unpacked = new byte[expectedResponse.Length];
        if (BinaryPrimitives.ReadUInt32LittleEndian(body) != unpacked.Length ||
            BinaryPrimitives.ReadUInt32LittleEndian(body.AsSpan(4)) != body.Length - 8 ||
            LZ4Codec.Decode(body.AsSpan(8), unpacked) != unpacked.Length ||
            !unpacked.AsSpan().SequenceEqual(expectedResponse))
            throw new InvalidDataException("Unexpected TCPRequest response payload.");

        using var incomplete = new MemoryStream(maskedRequest[..^1]);
        try
        {
            await codec.ReadRequestAsync(incomplete, token);
            throw new InvalidDataException("A truncated TCPRequest was accepted.");
        }
        catch (EndOfStreamException)
        {
            // The request ends before the advertised payload length.
        }
    }

    private static void CheckSuccessPreflight()
    {
        CheckPreflightResponse(StoveProbe.BuildSuccessPreflight(), null);
        CheckPreflightResponse(StoveProbe.BuildCharacterPreflight(), "world_eu");
    }

    private static void CheckProfileSetterPreflight()
    {
        var reader = new MessagePackReader(StoveProbe.BuildProfileSetterPreflight());
        int outerFields = reader.ReadMapHeader();
        bool responseOk = false;
        bool sawResponse = false;
        bool hasProfileFields = false;

        for (int index = 0; index < outerFields; index++)
        {
            switch (reader.ReadString())
            {
                case "res":
                    responseOk = reader.ReadString() == "ok";
                    break;
                case "server_time":
                    if (reader.NextMessagePackType != MessagePackType.Integer)
                        throw new InvalidDataException("Profile preflight server_time must be an integer.");
                    reader.Skip();
                    break;
                case "response":
                    sawResponse = true;
                    int fields = reader.ReadMapHeader();
                    if (fields != 7)
                        throw new InvalidDataException("Profile preflight response has the wrong field count.");

                    bool successfulReturnCode = false;
                    bool hasReturnMessage = false;
                    bool hasCharacterList = false;
                    bool hasLocalId = false;
                    bool hasLocalPassword = false;
                    bool hasExpectedWorldId = false;
                    bool hasNumericNicknameNumber = false;
                    for (int field = 0; field < fields; field++)
                    {
                        switch (reader.ReadString())
                        {
                            case "return_code":
                                successfulReturnCode = reader.ReadInt32() == 0;
                                break;
                            case "return_message":
                                hasReturnMessage = reader.NextMessagePackType == MessagePackType.String;
                                reader.Skip();
                                break;
                            case "character_info_list":
                                hasCharacterList = CheckLocalCharacterList(ref reader);
                                break;
                            case "id":
                                hasLocalId = reader.ReadInt32() == 1;
                                break;
                            case "password":
                                hasLocalPassword = reader.ReadString() == "local-preflight";
                                break;
                            case "world_id":
                                hasExpectedWorldId = reader.ReadString() == "world_eu";
                                break;
                            case "nickname_no":
                                hasNumericNicknameNumber = reader.NextMessagePackType == MessagePackType.Integer &&
                                    reader.ReadInt32() == 1;
                                break;
                            default:
                                throw new InvalidDataException("Unexpected field in profile preflight response.");
                        }
                    }

                    hasProfileFields = successfulReturnCode && hasReturnMessage && hasCharacterList && hasLocalId &&
                        hasLocalPassword && hasExpectedWorldId && hasNumericNicknameNumber;
                    break;
                default:
                    throw new InvalidDataException("Unexpected top-level profile preflight field.");
            }
        }

        if (!reader.End || !responseOk || !sawResponse || !hasProfileFields)
            throw new InvalidDataException("Incomplete profile-setter preflight response.");
    }

    private static bool CheckLocalCharacterList(ref MessagePackReader reader)
    {
        if (reader.ReadArrayHeader() != 1 || reader.ReadMapHeader() != 7)
            return false;

        bool hasNickname = false;
        bool hasCharacterNumber = false;
        bool hasWorld = false;
        bool hasGameId = false;
        bool hasChannelId = false;
        bool hasProfileImage = false;
        bool hasLevel = false;
        for (int field = 0; field < 7; field++)
        {
            switch (reader.ReadString())
            {
                case "nickname":
                    hasNickname = reader.ReadString() == "E7Local";
                    break;
                case "nickname_no":
                    hasCharacterNumber = reader.ReadInt32() == 1;
                    break;
                case "world_id":
                    hasWorld = reader.ReadString() == "world_eu";
                    break;
                case "game_id":
                    hasGameId = reader.NextMessagePackType == MessagePackType.String;
                    reader.Skip();
                    break;
                case "channel_id":
                    hasChannelId = reader.NextMessagePackType == MessagePackType.String;
                    reader.Skip();
                    break;
                case "profile_img_url":
                    hasProfileImage = reader.NextMessagePackType == MessagePackType.String;
                    reader.Skip();
                    break;
                case "level":
                    hasLevel = reader.NextMessagePackType == MessagePackType.String;
                    reader.Skip();
                    break;
                default:
                    throw new InvalidDataException("Unexpected character_info_list field.");
            }
        }

        return hasNickname && hasCharacterNumber && hasWorld && hasGameId && hasChannelId &&
            hasProfileImage && hasLevel;
    }

    private static void CheckLoginChainDefaults()
    {
        var challenge = new MessagePackReader(StoveLoginResponses.BuildChallenge());
        int challengeFields = challenge.ReadMapHeader();
        bool hasSuccess = false;
        bool hasCookie = false;
        bool hasR1 = false;
        bool hasR2 = false;
        for (int index = 0; index < challengeFields; index++)
        {
            switch (challenge.ReadString())
            {
                case "res":
                    hasSuccess = challenge.ReadString() == "ok";
                    break;
                case "cookie":
                    hasCookie = challenge.ReadString()?.Length == 44;
                    break;
                case "r1":
                    hasR1 = challenge.ReadInt32() == 1234;
                    break;
                case "r2":
                    hasR2 = challenge.ReadInt32() == 5678;
                    break;
                default:
                    throw new InvalidDataException("Unexpected login challenge field.");
            }
        }
        if (challengeFields != 4 || !challenge.End || !hasSuccess || !hasCookie || !hasR1 || !hasR2)
            throw new InvalidDataException("Login challenge response does not match the captured shape.");

        var account = new MessagePackReader(StoveLoginResponses.BuildAccountResponse());
        int accountFields = account.ReadMapHeader();
        bool accountOk = false;
        bool accountId = false;
        bool accountSession = false;
        bool accountAdditional = false;
        bool accountData = false;
        for (int index = 0; index < accountFields; index++)
        {
            switch (account.ReadString())
            {
                case "res":
                    accountOk = account.ReadString() == "ok";
                    break;
                case "id":
                    accountId = account.ReadInt64() == 1;
                    break;
                case "session":
                    accountSession = account.ReadString() == "e7-local-session";
                    break;
                case "additional":
                    accountAdditional = account.ReadMapHeader() == 0;
                    break;
                case "account_data":
                    accountData = CheckLocalAccountData(ref account);
                    break;
                default:
                    throw new InvalidDataException("Unexpected login account response field.");
            }
        }
        if (accountFields != 5 || !account.End || !accountOk || !accountId || !accountSession ||
            !accountAdditional || !accountData)
            throw new InvalidDataException("Login account response does not match the local template.");

        var lobby = new MessagePackReader(StoveLoginResponses.BuildLobbyUpdate());
        int lobbyFields = lobby.ReadMapHeader();
        bool lobbyOk = false;
        for (int index = 0; index < lobbyFields; index++)
        {
            string key = lobby.ReadString()!;
            if (key == "res")
                lobbyOk = lobby.ReadString() == "ok";
            else
                lobby.Skip();
        }
        if (lobbyFields != 29 || !lobby.End || !lobbyOk)
            throw new InvalidDataException("Lobby response template does not match the captured shape.");
    }

    private static void CheckLoginChainRouting()
    {
        CheckLoginRoute(
            "login_t1", "/api/login_t1", [], "local login challenge", expectedField: "cookie");
        CheckLoginRoute(
            "login_t1", "/api/login_t1", ["launch"], "local synthetic account response", expectedField: "account_data");
        CheckLoginRoute(
            "stove_gs", "/api/stove_gs", [], "local game-server selection response", expectedField: "res");
        CheckLoginRoute(
            "lobby_update", "/api/lobby_update", [], "local synthetic lobby response", expectedField: "res");
        CheckLoginRoute(
            "save_config_datas", "/api/save_config_datas", [], "local config-save response", expectedField: "res");
        CheckLoginRoute(
            "update_account_growth_index_score", "/api/update_account_growth_index_score", [],
            "local growth-index response", expectedField: "reward_info");
        CheckLoginRoute(
            "get_contents_data", "/api/get_contents_data", [], "local contents-data response", expectedField: "caller");
        CheckLoginRoute(
            "market_episode_integrated", "/api/market_episode_integrated", [], "local market response", expectedField: "tab");
        CheckLoginRoute(
            "update_condition_list", "/api/update_condition_list", [], "local condition-update response", expectedField: "conditions");

        var (profile, profileMode) = StoveProbe.BuildResponse(
            StoveProbe.ResponseMode.LoginChain, "stove_req_get_character", "/api/stove_req_get_character",
            new HashSet<string>(), new Dictionary<string, string>(StringComparer.Ordinal));
        if (profile is null || profileMode != "profile-setter preflight")
            throw new InvalidDataException("Login-chain profile response was not routed.");

        var (unknown, _) = StoveProbe.BuildResponse(
            StoveProbe.ResponseMode.LoginChain, "unobserved_command", "/api/unobserved_command",
            new HashSet<string>(), new Dictionary<string, string>(StringComparer.Ordinal));
        if (unknown is not null)
            throw new InvalidDataException("An unobserved login-chain command received a synthetic response.");
    }

    private static void CheckLoginRoute(
        string command,
        string path,
        string[] parameterKeys,
        string expectedMode,
        string expectedField)
    {
        var (payload, mode) = StoveProbe.BuildResponse(
            StoveProbe.ResponseMode.LoginChain, command, path,
            new HashSet<string>(parameterKeys, StringComparer.Ordinal),
            new Dictionary<string, string>(StringComparer.Ordinal));
        if (payload is null || mode != expectedMode)
            throw new InvalidDataException($"Login-chain request {command} was not routed to {expectedMode}.");

        var reader = new MessagePackReader(payload);
        int fields = reader.ReadMapHeader();
        bool foundExpectedField = false;
        bool success = false;
        for (int index = 0; index < fields; index++)
        {
            string key = reader.ReadString()!;
            foundExpectedField |= key == expectedField;
            if (key == "res")
                success = reader.ReadString() == "ok";
            else
                reader.Skip();
        }

        if (!reader.End || !foundExpectedField || !success)
            throw new InvalidDataException($"Login-chain response for {command} is incomplete.");
    }

    private static bool CheckLocalAccountData(ref MessagePackReader reader)
    {
        int fields = reader.ReadMapHeader();
        bool hasLocalId = false;
        bool hasLocalName = false;
        bool hasLocalSession = false;
        bool hasLocalUnitCount = false;
        bool hasLocalMainUnit = false;
        bool hasLocalUnit = false;

        for (int index = 0; index < fields; index++)
        {
            switch (reader.ReadString())
            {
                case "id":
                    hasLocalId = reader.ReadInt64() == 1;
                    break;
                case "name":
                    hasLocalName = reader.ReadString() == "E7Local";
                    break;
                case "session":
                    hasLocalSession = reader.ReadString() == "e7-local-session";
                    break;
                case "unit_count":
                    hasLocalUnitCount = reader.ReadInt64() == 1;
                    break;
                case "main_unit":
                    hasLocalMainUnit = reader.ReadInt64() == 1001;
                    break;
                case "units":
                    hasLocalUnit = CheckLocalUnit(ref reader);
                    break;
                default:
                    reader.Skip();
                    break;
            }
        }

        return fields == 134 && hasLocalId && hasLocalName && hasLocalSession && hasLocalUnitCount &&
            hasLocalMainUnit && hasLocalUnit;
    }

    private static bool CheckLocalUnit(ref MessagePackReader reader)
    {
        if (reader.ReadMapHeader() != 1 || reader.ReadString() != "1001")
            return false;

        int fields = reader.ReadMapHeader();
        bool hasId = false;
        bool hasCode = false;
        for (int index = 0; index < fields; index++)
        {
            switch (reader.ReadString())
            {
                case "id":
                    hasId = reader.ReadInt64() == 1001;
                    break;
                case "code":
                    hasCode = reader.ReadString() == "c2007";
                    break;
                default:
                    reader.Skip();
                    break;
            }
        }

        return fields == 11 && hasId && hasCode;
    }

    private static void CheckPreflightResponse(byte[] payload, string? expectedWorldId)
    {
        var reader = new MessagePackReader(payload);
        int outerFields = reader.ReadMapHeader();
        bool responseOk = false;
        bool sawResponse = false;

        for (int index = 0; index < outerFields; index++)
        {
            string key = reader.ReadString()!;
            switch (key)
            {
                case "res":
                    responseOk = reader.ReadString() == "ok";
                    break;
                case "server_time":
                    if (reader.NextMessagePackType != MessagePackType.Integer)
                        throw new InvalidDataException("Preflight server_time must be an integer.");
                    reader.Skip();
                    break;
                case "response":
                    sawResponse = true;
                    int fields = reader.ReadMapHeader();
                    if (fields != (expectedWorldId is null ? 3 : 4))
                        throw new InvalidDataException("Preflight response has the wrong field count.");
                    bool successfulReturnCode = false;
                    bool hasLocalId = false;
                    bool hasLocalPassword = false;
                    bool hasExpectedWorldId = false;
                    for (int field = 0; field < fields; field++)
                    {
                        switch (reader.ReadString())
                        {
                            case "return_code":
                                successfulReturnCode = reader.ReadInt32() == 0;
                                break;
                            case "id":
                                hasLocalId = reader.ReadInt32() == 1;
                                break;
                            case "password":
                                hasLocalPassword = reader.ReadString() == "local-preflight";
                                break;
                            case "world_id":
                                if (expectedWorldId is null)
                                    throw new InvalidDataException("Missing-world preflight unexpectedly includes world_id.");
                                hasExpectedWorldId = reader.ReadString() == expectedWorldId;
                                break;
                            default:
                                throw new InvalidDataException("Unexpected field in preflight response.");
                        }
                    }

                    if (!successfulReturnCode || !hasLocalId || !hasLocalPassword ||
                        (expectedWorldId is not null && !hasExpectedWorldId))
                        throw new InvalidDataException("Preflight response fields do not match the selected local validation stage.");
                    break;
                default:
                    throw new InvalidDataException("Unexpected top-level preflight field.");
            }
        }

        if (!reader.End || !responseOk || !sawResponse)
            throw new InvalidDataException("Incomplete success-preflight response.");
    }
}
