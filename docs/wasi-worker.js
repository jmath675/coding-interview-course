// Runs one compiled C++ program with just enough of WASI to print and exit.
class Exit extends Error {}
onmessage = async ({ data: { id, wasm } }) => {
  let out = "", memory;
  const dec = new TextDecoder(), view = () => new DataView(memory.buffer);
  const wasi = {
    fd_write(fd, iovs, count, written) {
      const v = view(); let total = 0;
      for (let i = 0; i < count; i++) {
        const at = v.getUint32(iovs + 8 * i, true), len = v.getUint32(iovs + 8 * i + 4, true);
        if (out.length < 1e6) out += dec.decode(new Uint8Array(memory.buffer, at, len), { stream: true });
        total += len;
      }
      v.setUint32(written, total, true); return 0;
    },
    proc_exit(code) { throw new Exit(String(code)); },
    clock_time_get(clock, precision, at) { view().setBigUint64(at, BigInt(Math.round((clock ? performance.now() : Date.now()) * 1e6)), true); return 0; },
    random_get(at, len) { crypto.getRandomValues(new Uint8Array(memory.buffer, at, len)); return 0; },
    environ_sizes_get(a, b) { view().setUint32(a, 0, true); view().setUint32(b, 0, true); return 0; },
    environ_get: () => 0,
    fd_fdstat_get(fd, at) { new Uint8Array(memory.buffer, at, 24).fill(0); view().setUint8(at, 2); return fd < 3 ? 0 : 8; }
  };
  const other = () => 8;                         // "bad file descriptor" for everything else
  try {
    const { instance } = await WebAssembly.instantiate(wasm, { wasi_snapshot_preview1: new Proxy(wasi, { get: (t, k) => t[k] || other }) });
    memory = instance.exports.memory;
    postMessage({ id, started: true });
    const t = performance.now();
    let crash = "";
    try { instance.exports._start(); }
    catch (e) {
      if (e instanceof RangeError) crash = "Stack overflow. Look for recursion that never reaches its base case.";
      else if (!(e instanceof Exit)) crash = /unreachable/.test(e.message) ? "The program aborted. The usual causes are an index out of range, reading an empty container, or a missing return." : /out of bounds/.test(e.message) ? "The program used memory it doesn't own, or ran out of stack." : "The program crashed: " + e.message;
    }
    postMessage({ id, stdout: out, crash, ms: Math.round(performance.now() - t) });
  } catch (e) { postMessage({ id, error: "The program couldn't start: " + (e.message || e) }); }
};
