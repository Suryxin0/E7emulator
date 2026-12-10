using System.Buffers.Binary;
using System.Net;
using System.Net.Sockets;
using E7.Server.Gateway;
using K4os.Compression.LZ4;

internal static class TcpRequestChecks
{
    public static async Task RunAsync()
    {
        using var timeout = new CancellationTokenSource(TimeSpan.FromSeconds(10));
        var token = timeout.Token;
        var codec = new TcpRequestCodec(Enumerable.Range(0, 256).Select(index => (byte)index).ToArray());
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
}
