// Clang and LLD, compiled to WebAssembly, turn C++ into a WebAssembly program.
const real = self.fetch.bind(self), SIZE = { "llvm.core.wasm": 0, "llvm-resources.tar": 0 };
let job = 0, got = 0;
const TOTAL = 26e6;
// The two large files are stored gzipped. Unpack them as they arrive.
// This must be in place before the compiler is imported, because it keeps its own reference to fetch.
self.fetch = async (url, options) => {
  const name = String(url).split("/").pop();
  if (!(name in SIZE)) return real(url, options);
  const r = await real(new URL("./vendor/clang/" + name + ".gz", import.meta.url));
  if (!r.ok) throw new Error(`${name} didn't load (${r.status})`);
  const count = new TransformStream({ transform(chunk, c) {
    got += chunk.length;
    postMessage({ id: job, note: `Loading the C++ compiler, ${Math.round(got / 1e6)} of 26 MB (first time only)`, share: Math.min(1, got / TOTAL) });
    c.enqueue(chunk);
  } });
  const body = r.body.pipeThrough(count).pipeThrough(new DecompressionStream("gzip"));
  return new Response(body, { headers: { "Content-Type": name.endsWith("wasm") ? "application/wasm" : "application/x-tar" } });
};
let tools = null;
const HEADERS = "algorithm array bit bitset cassert cctype chrono climits cmath compare concepts cstdint cstdio cstdlib cstring deque forward_list functional initializer_list iomanip iostream iterator limits list map memory numeric optional queue random ranges set span sstream stack string string_view tuple type_traits unordered_map unordered_set utility variant vector";
const STD = "#pragma once\n" + HEADERS.split(" ").map(h => `#include <${h}>`).join("\n") + "\n";
const LIB = "/usr/lib/wasm32-wasip1";
onmessage = async ({ data: { id, source, report } }) => {
  job = id;
  let err = "";
  const dec = new TextDecoder(), options = { fetchProgress() {}, stdout: null, stderr: b => { if (b) err += dec.decode(b, { stream: true }); } };
  try {
    const { commands } = await (tools ||= import("./vendor/clang/bundle.js"));
    await commands["clang++"](["--version"], {}, { ...options, stdout() {} });
    postMessage({ id, note: "Compiling C++" });
    postMessage({ id, started: true });
    let files;
    try {
      files = await commands["clang++"](["-std=c++20", "-O1", "-fno-exceptions", "-Wall", "-Wno-unused-parameter", "-Wno-sign-compare", "-Wno-missing-braces", "-fno-color-diagnostics",
        "-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE", "-I.", "-c", "main.cpp", "-o", "main.o"],
        { "main.cpp": source, "report.h": report, bits: { "stdc++.h": STD } }, options);
      files = await commands["wasm-ld"](["-L" + LIB, LIB + "/crt1-command.o", "main.o", "-lc++", "-lc++abi", "-lc", "/usr/lib/wasm32-unknown-wasip1/libclang_rt.builtins.a",
        "-z", "stack-size=16777216", "--stack-first", "-o", "main.wasm"], files, options);
    } catch (e) {
      if (!err) throw e;
      return postMessage({ id, compile: err.trim() });
    }
    postMessage({ id, wasm: files["main.wasm"] });
  } catch (e) { postMessage({ id, error: "The C++ compiler couldn't start: " + (e.message || e) }); }
};
