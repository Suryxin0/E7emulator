using System.Buffers;
using System.Net;
using System.Net.Sockets;
using MessagePack;

namespace E7.Server.Gateway;

internal static class StoveProbe
{
    private const string CharacterCommand = "stove_req_get_character";
    private const string CharacterPath = "/api/" + CharacterCommand;

    public static async Task RunAsync(TcpRequestCodec codec, CancellationToken stoppingToken)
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
                    if (!IsCharacterLookup(request))
                    {
                        Console.WriteLine("STOVE probe ignored an unsupported request.");
                        continue;
                    }

                    var response = codec.EncodeResponse(BuildDiagnostic());
                    await stream.WriteAsync(response, deadline.Token);
                    Console.WriteLine($"STOVE probe answered {CharacterCommand} with {response.Length} bytes.");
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

    private static bool IsCharacterLookup(ReadOnlyMemory<byte> request)
    {
        var reader = new MessagePackReader(request);
        int entries = reader.ReadMapHeader();
        string? command = null;
        string? path = null;
        bool hasParams = false;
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
        return reader.End && hasParams && command == CharacterCommand && path == CharacterPath;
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
}
