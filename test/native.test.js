const assert = require('node:assert/strict');
const net = require('node:net');
const test = require('node:test');

const { StreamClient, StreamServer } = require('../index');

async function findAvailablePort() {
  const probe = net.createServer();
  await new Promise((resolve, reject) => {
    probe.once('error', reject);
    probe.listen(0, '127.0.0.1', resolve);
  });
  const { port } = probe.address();
  await new Promise((resolve, reject) => {
    probe.close((error) => error ? reject(error) : resolve());
  });
  return port;
}

test('native server and client connect and stop cleanly', { timeout: 3000 }, async () => {
  const port = await findAvailablePort();
  const server = new StreamServer(port);
  let client;

  try {
    server.start();
    client = new StreamClient('127.0.0.1', port);
    await new Promise((resolve) => setTimeout(resolve, 25));
    assert.doesNotThrow(() => {
      client.startReceiving();
      client.send('client-to-server');
      server.broadcast('server-to-client');
    });
    await new Promise((resolve) => setTimeout(resolve, 25));
  } finally {
    assert.doesNotThrow(() => client?.stop());
    assert.doesNotThrow(() => server.stop());
  }
});
