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
        ProfileSetter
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
                    if (!TryReadRequest(request, out string? command, out string? path, out bool hasParams))
                    {
                        Console.WriteLine("STOVE probe received a malformed MessagePack request.");
                        continue;
                    }

                    Console.WriteLine($"STOVE probe received {command ?? "<missing command>"} {path ?? "<missing path>"}.");
                    if (!hasParams || command != CharacterCommand || path != CharacterPath)
                    {
                        Console.WriteLine("STOVE probe ignored an unsupported request.");
                        continue;
                    }

                    var (payload, modeName) = responseMode switch
                    {
                        ResponseMode.Diagnostic => (BuildDiagnostic(), "diagnostic"),
                        ResponseMode.MissingWorldId => (BuildSuccessPreflight(), "success preflight"),
                        ResponseMode.MissingCharacterNumber => (BuildCharacterPreflight(), "character preflight"),
                        ResponseMode.ProfileSetter => (BuildProfileSetterPreflight(), "profile-setter preflight"),
                        _ => throw new ArgumentOutOfRangeException(nameof(responseMode), responseMode, null)
                    };
                    var response = codec.EncodeResponse(payload);
                    await stream.WriteAsync(response, deadline.Token);
                    Console.WriteLine($"STOVE probe sent the {modeName} for {CharacterCommand} ({response.Length} bytes).");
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
        out bool hasParams)
    {
        var reader = new MessagePackReader(request);
        int entries = reader.ReadMapHeader();
        command = null;
        path = null;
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
                    reader.Skip();
                    break;
                default:
                    reader.Skip();
                    break;
            }
        }
        return reader.End;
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
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(3);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("server_time");
        writer.Write(DateTimeOffset.UtcNow.ToUnixTimeSeconds());
        writer.Write("response");
        writer.WriteMapHeader(6);
        writer.Write("return_code");
        writer.Write(0);
        writer.Write("id");
        writer.Write(1);
        writer.Write("password");
        writer.Write("local-preflight");
        writer.Write("world_id");
        writer.Write("world_eu");
        writer.Write("nickname_no");
        writer.Write(1);
        writer.Write("nickname");
        writer.Write("E7LocalProbe");
        writer.Flush();
        return output.WrittenSpan.ToArray();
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
