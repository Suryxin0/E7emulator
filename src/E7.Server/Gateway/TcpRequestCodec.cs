using System.Buffers.Binary;
using System.Security.Cryptography;
using K4os.Compression.LZ4;

namespace E7.Server.Gateway;

/// <summary>Reads TCPRequest envelopes and wraps MessagePack responses for the STOVE client.</summary>
public sealed class TcpRequestCodec
{
    private const int HeaderSize = 4;
    private const int ResponseHeaderSize = 8;
    private const int MaxPayloadSize = 0xFF_FFFF;
    private const int MaskSize = 256;
    private readonly byte[] mask;

    public TcpRequestCodec(ReadOnlySpan<byte> mask)
    {
        if (mask.Length != MaskSize)
            throw new ArgumentException("A TCPRequest mask must be 256 bytes.", nameof(mask));

        this.mask = mask.ToArray();
    }

    public static TcpRequestCodec FromClientExecutable(string path)
    {
        using var input = File.OpenRead(path);
        input.Position = Convert.ToHexString(SHA256.HashData(input)) switch
        {
            "09CA7B4B14863EB98D6E3C0F1650F27D89CC2401ED73E6C744ABE7D859CAC275" => 0x20A8600, // 1.0.1031.0
            "A44A49539A79F0EF05586D6FBC0EAC166FF3F8CFF8A223464C57A5FF8353FB98" => 0x20C4C00, // 1.0.1053.0
            _ => throw new InvalidDataException("Expected a verified STOVE 1.0.1031.0 or 1.0.1053.0 executable.")
        };
        Span<byte> mask = stackalloc byte[MaskSize];
        input.ReadExactly(mask);
        return new TcpRequestCodec(mask);
    }

    // The caller deserializes the returned MessagePack bytes according to the request schema.
    public async Task<byte[]> ReadRequestAsync(Stream input, CancellationToken cancellationToken = default)
    {
        var header = new byte[HeaderSize];
        await input.ReadExactlyAsync(header, cancellationToken);
        ApplyMask(header.AsSpan(1), header[0], 0);
        int length = (header[1] << 16) | (header[2] << 8) | header[3];
        if (length == 0)
            throw new InvalidDataException("Empty TCPRequest payload.");

        var payload = new byte[length];
        await input.ReadExactlyAsync(payload, cancellationToken);
        ApplyMask(payload, header[0], HeaderSize - 1);
        return payload;
    }

    public byte[] EncodeResponse(ReadOnlySpan<byte> messagePack, byte seed = 0)
    {
        if (messagePack.Length is 0 or > MaxPayloadSize)
            throw new ArgumentOutOfRangeException(nameof(messagePack));

        int maxCompressedSize = Math.Min(LZ4Codec.MaximumOutputSize(messagePack.Length),
            MaxPayloadSize - ResponseHeaderSize);
        var compressed = new byte[maxCompressedSize];
        int compressedSize = LZ4Codec.Encode(messagePack, compressed);
        if (compressedSize <= 0)
            throw new InvalidDataException("Compressed response exceeds the TCPRequest envelope.");

        int payloadSize = ResponseHeaderSize + compressedSize;
        var response = new byte[HeaderSize + payloadSize];
        response[0] = seed;
        response[1] = (byte)(payloadSize >> 16);
        response[2] = (byte)(payloadSize >> 8);
        response[3] = (byte)payloadSize;
        BinaryPrimitives.WriteUInt32LittleEndian(response.AsSpan(HeaderSize), (uint)messagePack.Length);
        BinaryPrimitives.WriteUInt32LittleEndian(response.AsSpan(HeaderSize + sizeof(uint)), (uint)compressedSize);
        compressed.AsSpan(0, compressedSize).CopyTo(response.AsSpan(HeaderSize + ResponseHeaderSize));
        ApplyMask(response.AsSpan(1), seed, 0);
        return response;
    }

    private void ApplyMask(Span<byte> data, byte seed, int offset)
    {
        if (seed == 0)
            return;

        for (int index = 0; index < data.Length; index++)
            data[index] ^= mask[(seed + offset + index) % MaskSize];
    }
}
