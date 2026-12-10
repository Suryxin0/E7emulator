using System.Buffers.Binary;
using System.Security.Cryptography;
using NSec.Cryptography;

namespace E7.Server.Gateway;

public sealed partial class GatewaySession : IDisposable
{
    private static readonly AeadAlgorithm Aead = AeadAlgorithm.ChaCha20Poly1305;
    private readonly Key clientKey, serverKey;
    private readonly byte[] clientNoncePrefix, serverNoncePrefix, contextHash;
    private readonly byte[] expectedClientProof;
    private bool active;
    private bool disposed;

    public ReadOnlyMemory<byte> ServerNonce { get; }
    public ReadOnlyMemory<byte> ServerProof { get; }

    private GatewaySession(Key clientKey, Key serverKey, byte[] clientNoncePrefix,
        byte[] serverNoncePrefix, byte[] contextHash, byte[] serverNonce)
    {
        this.clientKey = clientKey;
        this.serverKey = serverKey;
        this.clientNoncePrefix = clientNoncePrefix;
        this.serverNoncePrefix = serverNoncePrefix;
        this.contextHash = contextHash;
        ServerNonce = serverNonce;
        ServerProof = CreateFinish(serverKey, serverNoncePrefix, contextHash, "SERVER-FINISH"u8);
        expectedClientProof = CreateFinish(clientKey, clientNoncePrefix, contextHash, "CLIENT-FINISH"u8);
    }

    public static GatewaySession Begin(Key serverIdentity, ReadOnlySpan<byte> keyId,
        ReadOnlySpan<byte> clientPublicKey, ReadOnlySpan<byte> clientNonce)
    {
        ArgumentNullException.ThrowIfNull(serverIdentity);
        if (keyId.Length is < 1 or > 64)
            throw new ArgumentException("Key ID must contain 1 to 64 bytes.", nameof(keyId));
        foreach (byte value in keyId)
        {
            char c = (char)value;
            if (!char.IsAsciiLetterOrDigit(c) && c is not ('.' or '-' or '_'))
                throw new ArgumentException("Key ID contains an invalid character.", nameof(keyId));
        }
        if (clientPublicKey.Length != 32)
            throw new ArgumentException("An X25519 public key must contain 32 bytes.", nameof(clientPublicKey));
        if (clientNonce.Length != 32)
            throw new ArgumentException("Client nonce must contain 32 bytes.", nameof(clientNonce));

        var agreement = KeyAgreementAlgorithm.X25519;
        var peer = PublicKey.Import(agreement, clientPublicKey, KeyBlobFormat.RawPublicKey);
        using var secret = agreement.Agree(serverIdentity, peer)
            ?? throw new CryptographicException("X25519 agreement failed.");
        byte[] serverNonce = RandomNumberGenerator.GetBytes(32);
        byte[] contextHash = HashTranscript(keyId, clientPublicKey,
            serverIdentity.PublicKey.Export(KeyBlobFormat.RawPublicKey), clientNonce, serverNonce);
        byte[] clientPrefix = Derive(secret, contextHash, "EPIC7-GATEWAY-V1 C2S NONCE"u8, 4);
        byte[] serverPrefix = Derive(secret, contextHash, "EPIC7-GATEWAY-V1 S2C NONCE"u8, 4);
        Key clientKey = DeriveKey(secret, contextHash, "EPIC7-GATEWAY-V1 C2S KEY"u8);
        Key? serverKey = null;
        try
        {
            serverKey = DeriveKey(secret, contextHash, "EPIC7-GATEWAY-V1 S2C KEY"u8);
            return new GatewaySession(clientKey, serverKey, clientPrefix, serverPrefix, contextHash, serverNonce);
        }
        catch
        {
            clientKey.Dispose();
            serverKey?.Dispose();
            throw;
        }
    }

    private static byte[] HashTranscript(ReadOnlySpan<byte> keyId, ReadOnlySpan<byte> clientPublicKey,
        ReadOnlySpan<byte> serverPublicKey, ReadOnlySpan<byte> clientNonce, ReadOnlySpan<byte> serverNonce)
    {
        ReadOnlySpan<byte> suite = "x25519-hkdf-sha256-chacha20poly1305-v1"u8;
        using var hash = System.Security.Cryptography.IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
        hash.AppendData("EPIC7-GATEWAY-HS-V1\0\0\u0001"u8);
        Span<byte> length = stackalloc byte[2];
        BinaryPrimitives.WriteUInt16BigEndian(length, (ushort)suite.Length);
        hash.AppendData(length);
        hash.AppendData(suite);
        BinaryPrimitives.WriteUInt16BigEndian(length, (ushort)keyId.Length);
        hash.AppendData(length);
        hash.AppendData(keyId);
        hash.AppendData(clientPublicKey);
        hash.AppendData(serverPublicKey);
        hash.AppendData(clientNonce);
        hash.AppendData(serverNonce);
        return hash.GetHashAndReset();
    }

    private static byte[] Derive(SharedSecret secret, byte[] contextHash, ReadOnlySpan<byte> label, int length)
    {
        byte[] info = [.. label, .. contextHash];
        return KeyDerivationAlgorithm2.HkdfSha256.DeriveBytes(secret, contextHash, info, length);
    }

    private static Key DeriveKey(SharedSecret secret, byte[] contextHash, ReadOnlySpan<byte> label)
    {
        byte[] raw = Derive(secret, contextHash, label, 32);
        try
        {
            return Key.Import(Aead, raw, KeyBlobFormat.RawSymmetricKey);
        }
        finally
        {
            CryptographicOperations.ZeroMemory(raw);
        }
    }

    private static byte[] CreateFinish(Key key, byte[] noncePrefix, byte[] contextHash, ReadOnlySpan<byte> label)
    {
        byte[] nonce = new byte[12]; // Finish uses sequence zero in each direction.
        noncePrefix.CopyTo(nonce, 0);
        byte[] associatedData = [.. contextHash, .. label];
        return Aead.Encrypt(key, nonce, associatedData, ReadOnlySpan<byte>.Empty);
    }

    public void AcceptClientFinish(ReadOnlySpan<byte> proof)
    {
        ObjectDisposedException.ThrowIf(disposed, this);
        if (active)
        {
            Dispose();
            throw new InvalidOperationException("Client finish was already accepted.");
        }
        if (!CryptographicOperations.FixedTimeEquals(expectedClientProof, proof))
        {
            Dispose();
            throw new CryptographicException("Client finish authentication failed.");
        }
        CryptographicOperations.ZeroMemory(expectedClientProof);
        active = true;
    }

    private void RequireActive()
    {
        ObjectDisposedException.ThrowIf(disposed, this);
        if (!active)
            throw new InvalidOperationException("Client finish is required before exchanging frames.");
    }

    public void Dispose()
    {
        if (disposed)
            return;
        disposed = true;
        CryptographicOperations.ZeroMemory(expectedClientProof);
        clientKey.Dispose();
        serverKey.Dispose();
    }
}
