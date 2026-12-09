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
  if (typeof process !== "undefined" && process.env.BT_CAPTURE_MEMORY) ENV.BT_CAPTURE_MEMORY = process.env.BT_CAPTURE_MEMORY;
  if (typeof process !== "undefined" && process.env.BT_CAPTURE_SINK) ENV.BT_CAPTURE_SINK = process.env.BT_CAPTURE_SINK;
  if (typeof process !== "undefined" && process.env.BT_PAD_SCRIPT) ENV.BT_PAD_SCRIPT = process.env.BT_PAD_SCRIPT;
  if (typeof process !== "undefined" && process.env.BT_PAD_FRAMES) ENV.BT_PAD_FRAMES = process.env.BT_PAD_FRAMES;
  if (typeof process !== "undefined" && process.env.BT_RENDER) ENV.BT_RENDER = process.env.BT_RENDER;
  if (typeof process !== "undefined" && process.env.BT_SCALE) ENV.BT_SCALE = process.env.BT_SCALE;
  if (typeof process !== "undefined" && process.env.BT_STALL_MS) ENV.BT_STALL_MS = process.env.BT_STALL_MS;
  if (typeof process !== "undefined" && process.env.BT_SPIN_YIELD) ENV.BT_SPIN_YIELD = process.env.BT_SPIN_YIELD;
  if (typeof process !== "undefined" && process.env.BT_SPIN_DIAG) ENV.BT_SPIN_DIAG = process.env.BT_SPIN_DIAG;
  if (typeof process !== "undefined" && process.env.BT_SLOW_CALL_MS) ENV.BT_SLOW_CALL_MS = process.env.BT_SLOW_CALL_MS;
  // DEC-112: the phase B group list (phaseb.cpp reads it once at startup).
  if (typeof process !== "undefined" && process.env.BT_PHASEB) ENV.BT_PHASEB = process.env.BT_PHASEB;
  // Phase C (C5): the switch the geo-command replacements read once
  // (phaseb.cpp's bt_phasec_enabled).
  if (typeof process !== "undefined" && process.env.BT_PHASEC) ENV.BT_PHASEC = process.env.BT_PHASEC;
  // Phase C (C5): the converted mesh pack, mounted like /texpack so
  // btmesh_cache_load_dir (btweb_render.cpp's load_meshpack) can read it by
  // path. Off by default: no variable, no mount, no meshpack line in the log.
  var meshpackHost = typeof process !== 'undefined' && process.env.BT_MESHPACK;
  if (meshpackHost) {
    try { FS.mkdir('/meshpack'); } catch (e) {
      // already exists
    }
    // A folder that is not there mounts nothing: /meshpack stays empty and the
    // meshpack line reports meshes=0 (one line, run on).
    try {
      FS.mount(NODEFS, { root: meshpackHost }, '/meshpack');
      console.log('[pre.js] mounted /meshpack -> ' + meshpackHost);
    } catch (e) {
      // no [pre.js] line: the meshpack line is the only report.
    }
    ENV.BT_MESHPACK = '/meshpack';
  }
  // DEC-115: a replacement texture pack, mounted like /rom so the renderer can
  // open it by path (btweb_render.cpp reads BT_TEXPACK). Off by default: no
  // variable, no mount, no pack lines in the log.
  var texpackHost = typeof process !== 'undefined' && process.env.BT_TEXPACK_HOST_DIR;
  if (texpackHost) {
    try { FS.mkdir('/texpack'); } catch (e) {
      // already exists
    }
    // A folder that is not there mounts nothing: /texpack stays empty and the
    // renderer reports the missing manifest.json once (one warning, run on).
    try {
      FS.mount(NODEFS, { root: texpackHost }, '/texpack');
      console.log('[pre.js] mounted /texpack -> ' + texpackHost);
    } catch (e) {
      // no [pre.js] line: the renderer's warning is the only pack line.
    }
    ENV.BT_TEXPACK = '/texpack';
  }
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
