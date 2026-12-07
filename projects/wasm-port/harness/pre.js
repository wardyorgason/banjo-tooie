// Runs before the wasm module starts.  Mounts the directory that holds the ROM
// at /rom so the runtime can open it by name (game_id + ".z64").  Nothing is
// copied: NODEFS maps the host directory straight into the wasm filesystem.
Module.preRun = Module.preRun || [];
Module.preRun.push(function () {
  try {
    FS.mkdir('/rom');
  } catch (e) {
    // already exists
  }
  var romHost = (typeof process !== 'undefined' && process.env.BT_ROM_HOST_DIR) || '/home/ward/source/bt-bench/wasm/game/rom';
  FS.mount(NODEFS, { root: romHost }, '/rom');
  console.log('[pre.js] mounted /rom -> ' + romHost);
  if (typeof process !== 'undefined' && process.env.BT_PROBE_ADDRS) ENV.BT_PROBE_ADDRS = process.env.BT_PROBE_ADDRS;
  if (typeof process !== "undefined" && process.env.BT_TRACE_OVLS) ENV.BT_TRACE_OVLS = process.env.BT_TRACE_OVLS;
  if (typeof process !== "undefined" && process.env.BT_RAM_DUMP) ENV.BT_RAM_DUMP = process.env.BT_RAM_DUMP;
  if (typeof process !== "undefined" && process.env.BT_CAPTURE) ENV.BT_CAPTURE = process.env.BT_CAPTURE;
  if (typeof process !== "undefined" && process.env.BT_PAD_SCRIPT) ENV.BT_PAD_SCRIPT = process.env.BT_PAD_SCRIPT;
  if (typeof process !== "undefined" && process.env.BT_RENDER) ENV.BT_RENDER = process.env.BT_RENDER;
  if (typeof process !== "undefined" && process.env.BT_SCALE) ENV.BT_SCALE = process.env.BT_SCALE;
  // Probe output (audio WAV): BT_DUMP_HOST_DIR is mounted at /dump.
  var dumpHost = typeof process !== 'undefined' && process.env.BT_DUMP_HOST_DIR;
  if (dumpHost) {
    try { FS.mkdir('/dump'); } catch (e) {}
    FS.mount(NODEFS, { root: dumpHost }, '/dump');
    ENV.BT_WAV_PATH = '/dump/' + (process.env.BT_WAV_NAME || 'audio.wav');
    if (process.env.BT_WAV_SECONDS) ENV.BT_WAV_SECONDS = process.env.BT_WAV_SECONDS;
    console.log('[pre.js] mounted /dump -> ' + dumpHost + ', WAV ' + ENV.BT_WAV_PATH);
  }
});
