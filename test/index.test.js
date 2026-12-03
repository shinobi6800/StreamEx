const assert = require('node:assert/strict');
const Module = require('node:module');
const test = require('node:test');

const calls = [];

class NativeStreamServer {
  constructor(...args) {
    calls.push(['server:constructor', ...args]);
  }

  start() {
    calls.push(['server:start']);
  }

  broadcast(data) {
    calls.push(['server:broadcast', data]);
  }
}

class NativeStreamClient {
  constructor(...args) {
    calls.push(['client:constructor', ...args]);
  }

  send(data) {
    calls.push(['client:send', data]);
  }

  startReceiving() {
    calls.push(['client:startReceiving']);
  }
}

const originalLoad = Module._load;
Module._load = function (request, parent, isMain) {
  if (request === 'node-gyp-build') {
    return () => ({
      StreamServer: NativeStreamServer,
      StreamClient: NativeStreamClient
    });
  }

  return originalLoad.call(this, request, parent, isMain);
};

const { StreamClient, StreamServer } = require('../index');
Module._load = originalLoad;

test('StreamServer forwards construction and method calls', () => {
  calls.length = 0;
  const server = new StreamServer(8080);

  const originalLog = console.log;
  let startupMessage;
  console.log = (message) => {
    startupMessage = message;
  };
  try {
    server.start();
  } finally {
    console.log = originalLog;
  }
  server.broadcast('message');

  assert.equal(startupMessage, '[StreamX] Server started on port 8080');
  assert.deepEqual(calls, [
    ['server:constructor', 8080],
    ['server:start'],
    ['server:broadcast', 'message']
  ]);
});

test('StreamClient forwards defaults and method calls', () => {
  calls.length = 0;
  const client = new StreamClient();

  client.startReceiving();
  client.send('message');

  assert.deepEqual(calls, [
    ['client:constructor', '127.0.0.1', 9000],
    ['client:startReceiving'],
    ['client:send', 'message']
  ]);
});
