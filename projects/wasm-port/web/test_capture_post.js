'use strict';
const assert = require('assert');
const fs = require('fs');
const vm = require('vm');

const html = fs.readFileSync(__dirname + '/index.html', 'utf8');
const start = html.indexOf('  function captureFile(cap, file, ptr, size) {');
const end = html.indexOf('\n  function captureComplete(cap)', start);
assert(start >= 0 && end > start, 'captureFile source must exist in the page');
const source = html.slice(start, end);
const lines = [];
const status = { textContent: '', className: '' };
const context = {
  session: 'test-session',
  Module: { btMemory: () => new ArrayBuffer(32) },
  location: { origin: 'http://127.0.0.1:8082' },
  fetch: () => Promise.reject(new Error('server refused capture')),
  captureStatusEl: status,
  captureQueue: Promise.resolve(),
  captureFailed: false,
  captureInFlight: true,
  log: (line) => lines.push(line),
  Promise,
  Uint8Array,
  encodeURIComponent,
  Error
};
vm.createContext(context);
vm.runInContext(source + '\ncaptureFile("cap_42", "events.bin", 0, 4);', context);
setImmediate(() => {
  assert.strictEqual(status.textContent, 'capture error: server refused capture');
  assert.strictEqual(context.captureFailed, true);
  assert.strictEqual(context.captureInFlight, false);
  assert(lines.some((line) => line.includes('POST failed')));
  console.log('PASS rejected fetch shows error and clears in-flight without throwing');
});
