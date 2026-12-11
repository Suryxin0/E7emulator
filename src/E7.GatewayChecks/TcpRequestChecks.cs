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
                    if (fields != 6)
                        throw new InvalidDataException("Profile preflight response has the wrong field count.");

                    bool successfulReturnCode = false;
                    bool hasLocalId = false;
                    bool hasLocalPassword = false;
                    bool hasExpectedWorldId = false;
                    bool hasNumericNicknameNumber = false;
                    bool hasNickname = false;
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
                                hasExpectedWorldId = reader.ReadString() == "world_eu";
                                break;
                            case "nickname_no":
                                hasNumericNicknameNumber = reader.NextMessagePackType == MessagePackType.Integer &&
                                    reader.ReadInt32() == 1;
                                break;
                            case "nickname":
                                hasNickname = reader.ReadString() == "E7LocalProbe";
                                break;
                            default:
                                throw new InvalidDataException("Unexpected field in profile preflight response.");
                        }
                    }

                    hasProfileFields = successfulReturnCode && hasLocalId && hasLocalPassword &&
                        hasExpectedWorldId && hasNumericNicknameNumber && hasNickname;
                    break;
                default:
                    throw new InvalidDataException("Unexpected top-level profile preflight field.");
            }
        }

        if (!reader.End || !responseOk || !sawResponse || !hasProfileFields)
            throw new InvalidDataException("Incomplete profile-setter preflight response.");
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
