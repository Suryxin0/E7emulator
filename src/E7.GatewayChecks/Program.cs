using System.Buffers.Binary;
using System.Diagnostics;
using System.Net;
using System.Net.Sockets;
using System.Security.Cryptography;
using System.Text.Json;
using E7.Server.Gateway;
using NSec.Cryptography;

using var identity = Key.Create(KeyAgreementAlgorithm.X25519);
foreach (var scenario in Enum.GetValues<Scenario>())
{
    await CheckAsync(identity, scenario);
    Console.WriteLine($"PASS {scenario}");
}
await TcpRequestChecks.RunAsync();
Console.WriteLine("PASS TcpRequestAndLoginChainChecks");

static async Task CheckAsync(Key identity, Scenario scenario)
{
    using var deadline = new CancellationTokenSource(TimeSpan.FromSeconds(15));
    var token = deadline.Token;
    using var listener = new TcpListener(IPAddress.Loopback, 0);
    int? port = null;
    if (scenario == Scenario.Loopback)
    {
        listener.Start();
        port = ((IPEndPoint)listener.LocalEndpoint).Port;
    }

    var start = new ProcessStartInfo("node") { UseShellExecute = false, RedirectStandardInput = true,
        RedirectStandardOutput = true, RedirectStandardError = true, CreateNoWindow = true };
    start.ArgumentList.Add(Path.Combine(AppContext.BaseDirectory, "peer.mjs"));
    using var peer = Process.Start(start) ?? throw new InvalidOperationException("Could not start Node.");
    try
    {
        async Task<JsonElement> ReceiveAsync()
        {
            var line = await peer.StandardOutput.ReadLineAsync(token)
                ?? throw new InvalidDataException("Test peer closed its output early.");
            return JsonSerializer.Deserialize<JsonElement>(line);
        }

        var hello = await ReceiveAsync();
        byte[] keyId = "local-stub-v1"u8.ToArray();
        using var session = GatewaySession.Begin(identity, keyId, Bytes(hello, "clientPublicKey"), Bytes(hello, "clientNonce"));
        Expect<InvalidOperationException>(() => session.SealResponse(4, []));
        byte[] proof = session.ServerProof.ToArray();
        if (scenario == Scenario.InvalidServerProof) proof[0] ^= 1;
        await peer.StandardInput.WriteLineAsync(JsonSerializer.Serialize(new {
            keyId = Convert.ToHexString(keyId), serverNonce = Convert.ToHexString(session.ServerNonce.Span),
            serverPublicKey = Convert.ToHexString(identity.PublicKey.Export(KeyBlobFormat.RawPublicKey)),
            serverProof = Convert.ToHexString(proof), port
        }));
        peer.StandardInput.Close();
        if (scenario == Scenario.InvalidServerProof)
        {
            await peer.WaitForExitAsync(token);
            if (peer.ExitCode != 1 || await peer.StandardOutput.ReadLineAsync(token) != null)
                throw new InvalidDataException("Test peer failed to reject a bad server proof.");
            return;
        }

        var reply = await ReceiveAsync();
        byte[] clientProof = Bytes(reply, "clientProof");
        if (scenario == Scenario.InvalidClientProof)
        {
            clientProof[^1] ^= 1;
            Expect<CryptographicException>(() => session.AcceptClientFinish(clientProof));
            Expect<ObjectDisposedException>(() => session.SealResponse(4, []));
        }
        else
        {
            session.AcceptClientFinish(clientProof);
            var request = Bytes(reply, "request1");
            switch (scenario)
            {
                case Scenario.Loopback:
                    using (var connection = await listener.AcceptTcpClientAsync(token))
                    {
                        connection.ReceiveTimeout = connection.SendTimeout = 5000;
                        using var stream = connection.GetStream();
                        CheckRequest(session, stream, 4, "gateway-check"u8);
                        CheckRequest(session, stream, 5, []);
                        stream.Write(session.SealResponse(5, "ok"u8));
                        stream.Write(session.SealResponse(4, []));
                    }
                    break;
                case Scenario.PartialReads:
                    using (var stream = new ChunkedStream([..request, ..Bytes(reply, "request2")]))
                    {
                        CheckRequest(session, stream, 4, "gateway-check"u8);
                        CheckRequest(session, stream, 5, []);
                    }
                    break;
                case Scenario.BadTag:
                    request[^1] ^= 1;
                    Expect<CryptographicException>(() => session.ReadRequest(new MemoryStream(request)));
                    break;
                case Scenario.DuplicateSequence:
                    CheckRequest(session, new MemoryStream(request), 4, "gateway-check"u8);
                    Expect<InvalidDataException>(() => session.ReadRequest(new MemoryStream(request)));
                    break;
                case Scenario.WrongDirection:
                    Expect<CryptographicException>(() => session.ReadRequest(new MemoryStream(Bytes(reply, "serverFrame1"))));
                    break;
                case Scenario.Truncated:
                    Expect<EndOfStreamException>(() => session.ReadRequest(new MemoryStream(request[..^1])));
                    break;
                case Scenario.Oversized:
                    BinaryPrimitives.WriteUInt32LittleEndian(request, 0x0100_0000);
                    Expect<InvalidDataException>(() => session.ReadRequest(new MemoryStream(request[..4])));
                    break;
            }
            if (scenario is not (Scenario.Loopback or Scenario.PartialReads))
                Expect<ObjectDisposedException>(() => session.SealResponse(4, []));
        }
        await peer.WaitForExitAsync(token);
        if (peer.ExitCode != 0)
            throw new InvalidDataException($"Test peer exited with code {peer.ExitCode}.");
    }
    finally
    {
        if (!peer.HasExited) peer.Kill(entireProcessTree: true);
    }
}

static byte[] Bytes(JsonElement json, string name) =>
    Convert.FromHexString(json.GetProperty(name).GetString()!);

static void CheckRequest(GatewaySession session, Stream stream, ushort kind, ReadOnlySpan<byte> payload)
{
    var record = session.ReadRequest(stream);
    if (record.Kind != kind || !payload.SequenceEqual(record.Payload))
        throw new InvalidDataException("Decoded request differs from the expected record.");
}

static void Expect<T>(Action action) where T : Exception
{
    try { action(); }
    catch (T) { return; }
    throw new InvalidDataException($"Expected {typeof(T).Name}.");
}

enum Scenario { Loopback, PartialReads, InvalidServerProof, InvalidClientProof, BadTag, DuplicateSequence, WrongDirection, Truncated, Oversized }

sealed class ChunkedStream(byte[] bytes) : MemoryStream(bytes)
{
    public override int Read(Span<byte> buffer) => base.Read(buffer[..Math.Min(3, buffer.Length)]);
}
