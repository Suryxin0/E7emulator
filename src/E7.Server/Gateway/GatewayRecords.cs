using System.Buffers.Binary;
using System.Security.Cryptography;

namespace E7.Server.Gateway;

public sealed partial class GatewaySession
{
    private const int HeaderSize = 14;
    private const int TagSize = 16;
    private const int RecordOverhead = HeaderSize - sizeof(uint) + TagSize;
    private const int MaxEncodedLength = 0x00ff_ffff;
    private ulong nextRequest = 1;
    private ulong nextResponse = 1;

    // The connection owner serializes calls on this session. The input stream starts at a record boundary.
    public (ushort Kind, byte[] Payload) ReadRequest(Stream input)
    {
        RequireActive();
        try
        {
            Span<byte> header = stackalloc byte[HeaderSize];
            input.ReadExactly(header[..4]);
            uint length = BinaryPrimitives.ReadUInt32LittleEndian(header);
            if (length is < RecordOverhead or > MaxEncodedLength)
                throw new InvalidDataException("Invalid gateway record length.");

            input.ReadExactly(header[4..]);
            ushort kind = BinaryPrimitives.ReadUInt16LittleEndian(header[4..]);
            ulong sequence = BinaryPrimitives.ReadUInt64BigEndian(header[6..]);
            if (kind is not (4 or 5) || sequence != nextRequest || sequence == ulong.MaxValue)
                throw new InvalidDataException("Unexpected gateway record kind or sequence.");

            int payloadSize = (int)length - RecordOverhead;
            var ciphertext = new byte[payloadSize + TagSize];
            input.ReadExactly(ciphertext);
            byte[]? plaintext = Aead.Decrypt(clientKey, Nonce(clientNoncePrefix, header),
                AssociatedData(1, header), ciphertext);
            if (plaintext is null)
                throw new CryptographicException("Gateway record authentication failed.");

            nextRequest++;
            return (kind, plaintext);
        }
        catch
        {
            // The transport may already have consumed part of the rejected record.
            Dispose();
            throw;
        }
    }

    public byte[] SealResponse(ushort kind, ReadOnlySpan<byte> plaintext)
    {
        RequireActive();
        if (kind is not (4 or 5))
            throw new ArgumentOutOfRangeException(nameof(kind));
        if (plaintext.Length > MaxEncodedLength - RecordOverhead)
            throw new ArgumentOutOfRangeException(nameof(plaintext));
        if (nextResponse == ulong.MaxValue)
        {
            Dispose();
            throw new InvalidOperationException("Gateway response sequence exhausted.");
        }

        int encodedLength = plaintext.Length + RecordOverhead;
        var record = new byte[sizeof(uint) + encodedLength];
        var header = record.AsSpan(0, HeaderSize);
        BinaryPrimitives.WriteUInt32LittleEndian(header, (uint)encodedLength);
        BinaryPrimitives.WriteUInt16LittleEndian(header[4..], kind);
        BinaryPrimitives.WriteUInt64BigEndian(header[6..], nextResponse);
        Aead.Encrypt(serverKey, Nonce(serverNoncePrefix, header), AssociatedData(2, header),
            plaintext, record.AsSpan(HeaderSize));
        nextResponse++;
        return record;
    }

    private byte[] AssociatedData(byte direction, ReadOnlySpan<byte> header) =>
        [.."EPIC7-GATEWAY-FRAME-V1"u8, ..contextHash, direction, ..header];

    private static byte[] Nonce(byte[] prefix, ReadOnlySpan<byte> header) =>
        [..prefix, ..header[6..]];
}
