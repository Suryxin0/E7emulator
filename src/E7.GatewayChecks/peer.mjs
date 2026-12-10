import {
  createCipheriv, createHash, createPublicKey, diffieHellman,
  generateKeyPairSync, hkdfSync, randomBytes, timingSafeEqual,
} from 'node:crypto';
import { createInterface } from 'node:readline';
import { createConnection } from 'node:net';
import { once } from 'node:events';

const ascii = (value) => Buffer.from(value, 'ascii');
const suite = ascii('x25519-hkdf-sha256-chacha20poly1305-v1');
const empty = Buffer.alloc(0);

function decodeHex(value, size) {
  if (typeof value !== 'string' || value.length % 2 || /[^0-9a-f]/i.test(value)
      || (size !== undefined && value.length !== 2 * size)) {
    throw new Error('Invalid hex field');
  }
  return Buffer.from(value, 'hex');
}

function lengthPrefixed(value) {
  const size = Buffer.alloc(2);
  size.writeUInt16BE(value.length);
  return Buffer.concat([size, value]);
}

function directionKeys(direction, secret, digest) {
  function derive(purpose, size) {
    const label = ascii(`EPIC7-GATEWAY-V1 ${direction} ${purpose}`);
    return Buffer.from(hkdfSync('sha256', secret, digest, Buffer.concat([label, digest]), size));
  }
  return { key: derive('KEY', 32), prefix: derive('NONCE', 4) };
}

function seal(keys, sequence, aad, body) {
  const nonce = Buffer.concat([keys.prefix, sequence]);
  const cipher = createCipheriv('chacha20-poly1305', keys.key, nonce, { authTagLength: 16 });
  cipher.setAAD(aad, { plaintextLength: body.length });
  return Buffer.concat([cipher.update(body), cipher.final(), cipher.getAuthTag()]);
}

function frame(keys, digest, direction, kind, sequence, body) {
  const header = Buffer.alloc(14);
  header.writeUInt32LE(body.length + 26);
  header.writeUInt16LE(kind, 4);
  header.writeBigUInt64BE(sequence, 6);
  const aad = Buffer.concat([ascii('EPIC7-GATEWAY-FRAME-V1'), digest, Buffer.from([direction]), header]);
  return Buffer.concat([header, seal(keys, header.subarray(6), aad, body)]).toString('hex');
}

function respond(message, privateKey, clientPublicKey, clientNonce) {
  const serverPublicKey = decodeHex(message.serverPublicKey, 32);
  const serverNonce = decodeHex(message.serverNonce, 32);
  const serverProof = decodeHex(message.serverProof, 16);
  const keyId = decodeHex(message.keyId);
  const digest = createHash('sha256').update(Buffer.concat([
    ascii('EPIC7-GATEWAY-HS-V1'), Buffer.from([0, 0, 1]), lengthPrefixed(suite),
    lengthPrefixed(keyId), clientPublicKey, serverPublicKey, clientNonce, serverNonce,
  ])).digest();
  const remoteKey = createPublicKey({
    format: 'jwk', key: { kty: 'OKP', crv: 'X25519', x: serverPublicKey.toString('base64url') },
  });
  const secret = diffieHellman({ privateKey, publicKey: remoteKey });
  const c2s = directionKeys('C2S', secret, digest);
  const s2c = directionKeys('S2C', secret, digest);
  const finishSequence = Buffer.alloc(8);
  const expected = seal(s2c, finishSequence, Buffer.concat([digest, ascii('SERVER-FINISH')]), empty);
  if (!timingSafeEqual(expected, serverProof)) throw new Error('Server proof mismatch');
  const proof = seal(c2s, finishSequence, Buffer.concat([digest, ascii('CLIENT-FINISH')]), empty);
  return {
    clientProof: proof.toString('hex'),
    request1: frame(c2s, digest, 1, 4, 1n, ascii('gateway-check')),
    request2: frame(c2s, digest, 1, 5, 2n, empty),
    serverFrame1: frame(s2c, digest, 2, 5, 1n, ascii('ok')),
    serverFrame2: frame(s2c, digest, 2, 4, 2n, empty),
  };
}

async function run() {
  const { privateKey, publicKey } = generateKeyPairSync('x25519');
  const clientPublicKey = Buffer.from(publicKey.export({ format: 'jwk' }).x, 'base64url');
  const clientNonce = randomBytes(32);
  const lines = createInterface({ input: process.stdin, crlfDelay: Infinity });
  try {
    console.log(JSON.stringify({
      clientPublicKey: clientPublicKey.toString('hex'), clientNonce: clientNonce.toString('hex'),
    }));
    for await (const line of lines) {
      const hello = JSON.parse(line);
      const result = respond(hello, privateKey, clientPublicKey, clientNonce);
      console.log(JSON.stringify(result));
      if (hello.port !== null) {
        const socket = createConnection({ host: '127.0.0.1', port: hello.port });
        try {
          await once(socket, 'connect');
          const requests = Buffer.from(result.request1 + result.request2, 'hex');
          socket.write(requests.subarray(0, 2));
          socket.end(requests.subarray(2));
          const reply = [];
          for await (const chunk of socket) reply.push(chunk);
          if (!Buffer.concat(reply).equals(Buffer.from(result.serverFrame1 + result.serverFrame2, 'hex'))) {
            throw new Error('Unexpected response records');
          }
        } finally {
          socket.destroy();
        }
      }
      return;
    }
    throw new Error('Missing server hello');
  } finally {
    lines.close();
  }
}

try {
  await run();
} catch {
  console.error('Gateway peer check failed.');
  process.exitCode = 1;
}
