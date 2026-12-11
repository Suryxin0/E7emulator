using System.Buffers;
using System.Net;
using System.Net.Sockets;
using MessagePack;

namespace E7.Server.Gateway;

internal static class StoveProbe
{
    internal enum ResponseMode
    {
        Diagnostic,
        MissingWorldId,
        MissingCharacterNumber,
        ProfileSetter,
        LoginChain
    }

    private const string CharacterCommand = "stove_req_get_character";
    private const string CharacterPath = "/api/" + CharacterCommand;

    public static async Task RunAsync(TcpRequestCodec codec, ResponseMode responseMode, CancellationToken stoppingToken)
    {
        using var listener = new TcpListener(IPAddress.Loopback, 3333);
        listener.Start();
        Console.WriteLine($"STOVE probe listening on {listener.LocalEndpoint}");
        try
        {
            while (true)
            {
                using var client = await listener.AcceptTcpClientAsync(stoppingToken);
                using var deadline = CancellationTokenSource.CreateLinkedTokenSource(stoppingToken);
                deadline.CancelAfter(TimeSpan.FromSeconds(5));
                try
                {
                    using var stream = client.GetStream();
                    var request = await codec.ReadRequestAsync(stream, deadline.Token);
                    if (!TryReadRequest(request, out string? command, out string? path,
                        out HashSet<string> parameterKeys, out Dictionary<string, string> parameterStrings,
                        out bool hasParams))
                    {
                        Console.WriteLine("STOVE probe received a malformed MessagePack request.");
                        continue;
                    }

                    Console.WriteLine($"STOVE probe received {command ?? "<missing command>"} {path ?? "<missing path>"}.");
                    if (!hasParams || command is null || path is null)
                    {
                        Console.WriteLine("STOVE probe ignored an unsupported request.");
                        continue;
                    }

                    var (payload, modeName) = BuildResponse(
                        responseMode, command, path, parameterKeys, parameterStrings);
                    if (payload is null)
                    {
                        Console.WriteLine("STOVE probe ignored an unsupported request.");
                        continue;
                    }

                    var response = codec.EncodeResponse(payload);
                    await stream.WriteAsync(response, deadline.Token);
                    Console.WriteLine($"STOVE probe sent the {modeName} for {command} ({response.Length} bytes).");
                }
                catch (Exception error) when (error is IOException or SocketException or MessagePackSerializationException)
                {
                    Console.WriteLine("STOVE probe could not process the connection.");
                }
                catch (OperationCanceledException) when (!stoppingToken.IsCancellationRequested)
                {
                    Console.WriteLine("STOVE probe connection timed out.");
                }
            }
        }
        catch (OperationCanceledException) when (stoppingToken.IsCancellationRequested)
        {
        }
    }

    private static bool TryReadRequest(
        ReadOnlyMemory<byte> request,
        out string? command,
        out string? path,
        out HashSet<string> parameterKeys,
        out Dictionary<string, string> parameterStrings,
        out bool hasParams)
    {
        var reader = new MessagePackReader(request);
        int entries = reader.ReadMapHeader();
        command = null;
        path = null;
        parameterKeys = new HashSet<string>(StringComparer.Ordinal);
        parameterStrings = new Dictionary<string, string>(StringComparer.Ordinal);
        hasParams = false;
        for (int index = 0; index < entries; index++)
        {
            switch (reader.ReadString())
            {
                case "cmd":
                    command = reader.ReadString();
                    break;
                case "path":
                    path = reader.ReadString();
                    break;
                case "params":
                    hasParams = reader.NextMessagePackType == MessagePackType.Map;
                    if (hasParams)
                    {
                        int fields = reader.ReadMapHeader();
                        for (int parameter = 0; parameter < fields; parameter++)
                        {
                            string key = reader.ReadString()!;
                            parameterKeys.Add(key);
                            if ((key is "caller" or "tab") && reader.NextMessagePackType == MessagePackType.String)
                                parameterStrings[key] = reader.ReadString()!;
                            else
                                reader.Skip();
                        }
                    }
                    else
                    {
                        reader.Skip();
                    }
                    break;
                default:
                    reader.Skip();
                    break;
            }
        }
        return reader.End;
    }

    internal static (byte[]? Payload, string ModeName) BuildResponse(
        ResponseMode responseMode,
        string command,
        string path,
        HashSet<string> parameterKeys,
        Dictionary<string, string> parameterStrings)
    {
        if (responseMode == ResponseMode.LoginChain)
        {
            if (command == "stove_req_get_character" && path == CharacterPath)
                return (BuildProfileSetterPreflight(), "profile-setter preflight");
            if (command == "login_t1" && path == "/api/login_t1")
            {
                return parameterKeys.Contains("launch")
                    ? (StoveLoginResponses.BuildAccountResponse(), "local synthetic account response")
                    : (StoveLoginResponses.BuildChallenge(), "local login challenge");
            }

            if (command == "stove_gs" && path == "/api/stove_gs")
                return (StoveLoginResponses.BuildSimpleSuccess(), "local game-server selection response");
            if (command == "lobby_update" && path == "/api/lobby_update")
                return (StoveLoginResponses.BuildLobbyUpdate(), "local synthetic lobby response");
            if (command == "save_config_datas" && path == "/api/save_config_datas")
                return (StoveLoginResponses.BuildSimpleSuccess(), "local config-save response");
            if (command == "update_account_growth_index_score" && path == "/api/update_account_growth_index_score")
                return (StoveLoginResponses.BuildGrowthIndexSuccess(), "local growth-index response");
            if (command == "get_contents_data" && path == "/api/get_contents_data")
                return (StoveLoginResponses.BuildContentsSuccess(parameterStrings.GetValueOrDefault("caller", string.Empty)),
                    "local contents-data response");
            if (command == "market_episode_integrated" && path == "/api/market_episode_integrated")
                return (StoveLoginResponses.BuildMarketEpisodeSuccess(parameterStrings.GetValueOrDefault("tab", string.Empty)),
                    "local market response");
            if (command == "update_condition_list" && path == "/api/update_condition_list")
                return (StoveLoginResponses.BuildConditionUpdateSuccess(), "local condition-update response");

            return (null, string.Empty);
        }

        if (command != CharacterCommand || path != CharacterPath)
            return (null, string.Empty);

        return responseMode switch
        {
            ResponseMode.Diagnostic => (BuildDiagnostic(), "diagnostic"),
            ResponseMode.MissingWorldId => (BuildSuccessPreflight(), "success preflight"),
            ResponseMode.MissingCharacterNumber => (BuildCharacterPreflight(), "character preflight"),
            ResponseMode.ProfileSetter => (BuildProfileSetterPreflight(), "profile-setter preflight"),
            _ => (null, string.Empty)
        };
    }

    private static byte[] BuildDiagnostic()
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(3);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("server_time");
        writer.Write(DateTimeOffset.UtcNow.ToUnixTimeSeconds());
        writer.Write("response");
        writer.WriteMapHeader(2);
        writer.Write("return_code");
        writer.Write(-2);
        writer.Write("return_message");
        writer.Write("E7Emulator local TCPRequest probe received");
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildSuccessPreflight()
    {
        // Client 1.0.1053 reports its local world_id error before a profile setter call.
        return BuildSuccessPreflight(null);
    }

    internal static byte[] BuildCharacterPreflight()
    {
        // Include a valid Europe world ID while leaving nickname_no absent for the next local check.
        return BuildSuccessPreflight("world_eu");
    }

    internal static byte[] BuildProfileSetterPreflight()
    {
        return StoveLoginResponses.BuildProfileResponse();
    }

    private static byte[] BuildSuccessPreflight(string? worldId)
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(3);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("server_time");
        writer.Write(DateTimeOffset.UtcNow.ToUnixTimeSeconds());
        writer.Write("response");
        writer.WriteMapHeader(worldId is null ? 3 : 4);
        writer.Write("return_code");
        writer.Write(0);
        writer.Write("id");
        writer.Write(1);
        writer.Write("password");
        writer.Write("local-preflight");
        if (worldId is not null)
        {
            writer.Write("world_id");
            writer.Write(worldId);
        }
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }
}
