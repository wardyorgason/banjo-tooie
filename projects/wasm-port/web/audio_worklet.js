// AudioWorklet for the Banjo-Tooie WebAssembly build.
//
// Reads the game's audio from the ring buffer in wasm memory (game/web_io.cpp,
// struct AudioRing) through the SharedArrayBuffer of the wasm memory, and
// resamples it linearly from the game's AI frequency to the AudioContext rate.
//
// Ring control block (Int32 indices):
//   0 write_pos  1 read_pos  2 src_rate  3 consumer_active  4 underruns (events)
//   5 dropped_frames  6 capacity_frames  7 output peak (|sample| * 32768, the page
//   resets it);  float data from byte 32.
class BtAudioProcessor extends AudioWorkletProcessor {
  constructor(options) {
    super();
    const o = options.processorOptions;
    this.ctl = new Int32Array(o.buffer, o.ring, 8);
    this.data = new Float32Array(o.buffer, o.ring + 32, o.capacity * 2);
    this.mask = o.capacity - 1;
    this.frac = 0;
    this.primed = false;
    this.enabled = true;
    this.port.onmessage = (e) => {
      if (e.data && typeof e.data.enabled === 'boolean') {
        this.enabled = e.data.enabled;
        Atomics.store(this.ctl, 3, this.enabled ? 1 : 0);
      }
    };
    // consumer_active is set on the first process() call, not here: an
    // AudioContext that is still suspended (no user gesture yet) never calls
    // process(), and the game would fill the ring and drop everything.
    this.started = false;
  }

  process(inputs, outputs) {
    if (!this.started) {
      this.started = true;
      if (this.enabled) Atomics.store(this.ctl, 3, 1);
    }
    const out = outputs[0];
    const left = out[0];
    const right = out[1] || out[0];
    const n = left.length;
    const ctl = this.ctl;
    const d = this.data;
    const mask = this.mask;

    if (!this.enabled) {
      left.fill(0);
      right.fill(0);
      Atomics.store(ctl, 1, Atomics.load(ctl, 0)); // drop whatever is queued
      return true;
    }

    const srcRate = Atomics.load(ctl, 2) || 22050;
    const step = srcRate / sampleRate; // sampleRate: AudioWorkletGlobalScope
    const write = Atomics.load(ctl, 0);
    let read = Atomics.load(ctl, 1);
    let avail = (write - read) | 0;
    let frac = this.frac;
    let under = 0;

    // After an underrun, wait for ~50 ms of audio before playing again.
    if (!this.primed && avail >= Math.floor(srcRate / 20)) this.primed = true;

    for (let i = 0; i < n; i++) {
      while (frac >= 1 && avail >= 2) { frac -= 1; read = (read + 1) | 0; avail--; }
      if (!this.primed || avail < 2 || frac >= 1) {
        left[i] = 0; right[i] = 0;
        if (this.primed) { under++; this.primed = false; }
        continue;
      }
      const a = (read & mask) * 2;
      const b = ((read + 1) & mask) * 2;
      left[i] = d[a] + (d[b] - d[a]) * frac;
      right[i] = d[a + 1] + (d[b + 1] - d[a + 1]) * frac;
      frac += step;
    }

    this.frac = frac;
    Atomics.store(ctl, 1, read);
    if (under) Atomics.add(ctl, 4, under);
    let peak = 0;
    for (let i = 0; i < n; i++) {
      const a = Math.max(Math.abs(left[i]), Math.abs(right[i]));
      if (a > peak) peak = a;
    }
    const p = Math.min(32768, Math.round(peak * 32768));
    if (p > Atomics.load(ctl, 7)) Atomics.store(ctl, 7, p);
    return true;
  }
}

registerProcessor('bt-audio', BtAudioProcessor);
