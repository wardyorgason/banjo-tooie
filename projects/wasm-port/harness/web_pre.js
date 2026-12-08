// Browser build (bt_web): runs before main.  The page has already read the ROM
// the user picked (or fetched it from the local server) into Module.romData; it
// goes into the in-memory filesystem at /rom/<game_id>.z64, where the runtime
// looks for it.  Nothing is stored anywhere else.
Module.preRun = Module.preRun || [];
Module.preRun.push(function () {
  try {
    FS.mkdir('/rom');
  } catch (e) {
    // already exists
  }
  if (!Module.romData) {
    throw new Error('bt_web: no ROM data (Module.romData) was supplied by the page');
  }
  FS.writeFile('/rom/banjotooie_decompressed.z64', Module.romData);
  console.log('[web_pre.js] ROM written to /rom/banjotooie_decompressed.z64 (' + Module.romData.length + ' bytes)');
  Module.romData = null;

  // DEC-115: the replacement texture pack the page fetched (?texpack=). The
  // paths come from manifest.json and stay inside /texpack (the page rejects
  // ".." and absolute paths), so mkdir + writeFile per file is enough. Without
  // a pack nothing here runs and no pack line is logged.
  var files = Module.texpackFiles;
  if (files) {
    FS.mkdir('/texpack');
    var count = 0;
    for (var rel in files) {
      var parts = rel.split('/');
      var path = '/texpack';
      for (var i = 0; i < parts.length - 1; i++) {
        path += '/' + parts[i];
        try { FS.mkdir(path); } catch (e) {
          // already exists
        }
      }
      FS.writeFile(path + '/' + parts[parts.length - 1], files[rel]);
      count++;
    }
    console.log('[web_pre.js] wrote ' + count + ' texpack files to /texpack');
    Module.texpackFiles = null;
  }

  // Phase C (RENDERER-PHASEC.md): the converted-model pack the page fetched
  // (?phasec=1). The paths come from meshpack/manifest.json and stay inside
  // /meshpack (the page rejects ".." and absolute paths), so mkdir + writeFile
  // per file is enough, the same way as the texpack block. Without a pack
  // nothing here runs and no pack line is logged.
  var meshFiles = Module.meshpackFiles;
  if (meshFiles) {
    FS.mkdir('/meshpack');
    var meshCount = 0;
    for (var meshRel in meshFiles) {
      var meshParts = meshRel.split('/');
      var meshPath = '/meshpack';
      for (var j = 0; j < meshParts.length - 1; j++) {
        meshPath += '/' + meshParts[j];
        try { FS.mkdir(meshPath); } catch (e) {
          // already exists
        }
      }
      FS.writeFile(meshPath + '/' + meshParts[meshParts.length - 1], meshFiles[meshRel]);
      meshCount++;
    }
    console.log('[web_pre.js] wrote ' + meshCount + ' meshpack files to /meshpack');
    Module.meshpackFiles = null;
  }
});

// For the page (web/index.html), on the main browser thread only.
// The wasm memory's SharedArrayBuffer: the audio worklet and the input/stats
// views are made on it.  The blocks they use are static data in low memory, so
// a view made once stays valid if the memory grows later.
Module.btMemory = function () {
  if (typeof wasmMemory !== 'undefined' && wasmMemory) return wasmMemory.buffer;
  return HEAPU8.buffer;
};
// Worker pool state, for the "threads" status line.
Module.btPthreads = function () {
  if (typeof PThread === 'undefined') return null;
  return {
    running: PThread.runningWorkers ? PThread.runningWorkers.length : -1,
    unused: PThread.unusedWorkers ? PThread.unusedWorkers.length : -1
  };
};
