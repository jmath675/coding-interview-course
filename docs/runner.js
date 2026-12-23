// Runs a reader's code against a problem's tests.
//   Python  Pyodide, in a worker on this page
//   C++     Clang compiled to WebAssembly, in a worker on this page
//   Rust    the public Rust Playground (play.rust-lang.org)
//   Threads lesson 17's core problem needs real threads, so its Python and C++ go to Compiler Explorer (godbolt.org)
// Test programs report on lines that start with \x02, then fields split by \x1f:
//   B call | P call | F call, got, want | X call, message
const Runner = (() => {
  const THREADS = "17m";

  // ---------- the program around the reader's code ----------
  const CPP_TOP = `#include <bits/stdc++.h>
#include "report.h"
using namespace std;
#line 1 "solution.cpp"
`;
  const CPP_REPORT = `#pragma once
#include <bits/stdc++.h>
namespace report {
using namespace std;
inline string show(bool v) { return v ? "true" : "false"; }
inline string show(long long v) { return to_string(v); }
inline string show(int v) { return to_string(v); }
inline string show(const string& v) { return "\\"" + v + "\\""; }
template <class T> string show(const vector<T>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + show(T(v[i]));
    return s + "]";
}
inline void line(const char* kind, const string& a, const string& b = "", const string& c = "") {
    printf("\\n\\x02%s\\x1f%s\\x1f%s\\x1f%s\\n", kind, a.c_str(), b.c_str(), c.c_str());
    fflush(stdout);
}
template <class F, class T> void check(const char* call, F run, const T& want) {
    line("B", call);
    T got = run();
    if (got == want) line("P", call);
    else line("F", call, show(got), show(want));
}
[[noreturn]] inline void todo() {
    line("X", "", "Not written yet. Replace todo() with your code.");
    exit(0);
}
}
using report::check;
using report::todo;
#define CHECK(...) report::line((__VA_ARGS__) ? "P" : "F", #__VA_ARGS__)
`;
  const RUST_REPORT = `
#[allow(unused)]
mod report {
    use std::panic::{catch_unwind, set_hook, AssertUnwindSafe};
    use std::sync::Mutex;
    static LAST: Mutex<String> = Mutex::new(String::new());
    pub fn line(kind: &str, a: &str, b: &str, c: &str) {
        println!("\\n\\x02{kind}\\x1f{}\\x1f{b}\\x1f{c}", a.split_whitespace().collect::<Vec<_>>().join(" "));
    }
    pub fn guard(call: &str, run: impl FnOnce()) {
        set_hook(Box::new(|info| *LAST.lock().unwrap() = info.to_string().replace('\\n', " ")));
        line("B", call, "", "");
        if catch_unwind(AssertUnwindSafe(run)).is_err() {
            line("X", call, &LAST.lock().unwrap(), "");
        }
    }
    pub fn verdict(call: &str, ok: bool, got: String, want: String) {
        if ok { line("P", call, "", "") } else { line("F", call, &got, &want) }
    }
}
#[allow(unused)]
fn check<T: std::fmt::Debug + PartialEq>(call: &str, run: impl FnOnce() -> T, want: T) {
    report::guard(call, || {
        let got = run();
        report::verdict(call, got == want, format!("{got:?}"), format!("{want:?}"));
    });
}
#[allow(unused)]
macro_rules! assert_eq {
    ($a:expr, $b:expr $(, $($m:tt)+)?) => {
        match (&$a, &$b) { (a, b) => report::verdict(stringify!($a), *a == *b, format!("{a:?}"), format!("{b:?}")) }
    };
}
#[allow(unused)]
macro_rules! assert {
    ($a:expr $(, $($m:tt)+)?) => { report::verdict(stringify!($a), $a, "false".into(), "true".into()) };
}
`;
  const PY_REMOTE_END = `
import sys, traceback
try:
    tests()
    print("\\n\\x02P\\x1fall checks in tests()")
except NotImplementedError:
    print("\\n\\x02X\\x1f\\x1fNot written yet.")
except Exception:
    print("\\n\\x02X\\x1ftests()\\x1f" + traceback.format_exc().strip().replace("\\n", " | "))
`;
  function program(lang, id, code) {
    const test = PROBLEMS[id].test[lang];
    if (lang === "cpp") return CPP_TOP + code + '\n#line 1 "tests.cpp"\n' + test + "\n";
    if (lang === "rs") {
      const name = /#\[test\]\s*fn (\w+)/.exec(test)?.[1];
      return "#![allow(warnings)] " + code + RUST_REPORT + test.replace("#[test]", "") + (name ? `\nfn main() { report::guard("${name}", || ${name}()); }\n` : "\n");
    }
    return code + "\n\n" + test + "\n" + PY_REMOTE_END;
  }

  // ---------- reading the report ----------
  function read(text) {
    const cases = [], out = [];
    let open = null;
    for (const line of text.split("\n")) {
      if (line[0] !== "\x02") { out.push(line); continue; }
      const [kind, call, a, b] = line.slice(1).split("\x1f");
      if (kind === "B") open = call;
      else { cases.push({ ok: kind === "P", call, got: kind === "F" ? a : "", want: b || "", error: kind === "X" ? a.replace(/^panicked at \S+?:(\d+):\d+: ?/, "line $1: ") : "" }); open = null; }
    }
    // Rust brackets a whole core test with one B, which is only news if nothing followed it
    return { cases, open: cases.length ? open : open ?? "", output: out.join("\n").replace(/\n{2,}/g, "\n").trim() };
  }

  // ---------- workers ----------
  const workers = {}, jobs = {};
  let n = 0, active = null;
  function worker(name) {
    if (workers[name]) return workers[name];
    const w = workers[name] = new Worker(name + "-worker.js", { type: "module" });
    w.onmessage = e => {
      const job = jobs[e.data.id]; if (!job) return;
      if (e.data.note) job.note(e.data.note, e.data.share);
      else if (e.data.started) job.started?.();
      else { delete jobs[e.data.id]; e.data.error ? job.fail(new Error(e.data.error)) : job.done(e.data); }
    };
    w.onerror = e => { kill(name, "The code runner couldn't start" + (e.message ? ": " + e.message : ". Reload the page and try again.")); };
    return w;
  }
  function kill(name, why) {
    workers[name]?.terminate(); delete workers[name];
    for (const id in jobs) if (jobs[id].name === name) { const j = jobs[id]; delete jobs[id]; j.fail(new Error(why)); }
  }
  // The clock starts when the reader's code does, not while tools are loading.
  function ask(name, msg, note, limit) {
    return new Promise((ok, bad) => {
      let clock;
      const id = ++n, end = f => v => { clearTimeout(clock); active = null; f(v); };
      jobs[id] = { name, note, done: end(ok), fail: end(bad), started: () => { clock = setTimeout(() => kill(name, `Stopped after ${limit} seconds. Look for a loop that never ends.`), limit * 1000); } };
      active = name;
      worker(name).postMessage({ id, ...msg });
    });
  }

  // ---------- outside compilers ----------
  let abort = null;
  async function post(url, body, host) {
    abort = new AbortController();
    const clock = setTimeout(() => abort?.abort(), 45000);
    try {
      const r = await fetch(url, { method: "POST", signal: abort.signal, headers: { "Content-Type": "application/json", Accept: "application/json" }, body: JSON.stringify(body) });
      if (!r.ok) throw new Error(`${host} answered with error ${r.status}. Try again in a minute.`);
      return await r.json();
    } catch (e) {
      if (e.name === "AbortError") throw new Error("Stopped.");
      if (e instanceof TypeError) throw new Error(`Couldn't reach ${host}. Check your connection, or whether something is blocking it.`);
      throw e;
    } finally { clearTimeout(clock); abort = null; }
  }
  const text = part => (part || []).map(x => x.text).join("\n");
  async function godbolt(lang, source) {
    const [compiler, args] = lang === "cpp" ? ["g142", "-std=c++20 -O1 -pthread"] : ["python312", ""];
    const r = await post(`https://godbolt.org/api/compiler/${compiler}/compile`, {
      source, compiler, lang: lang === "cpp" ? "c++" : "python", allowStoreCodeDebug: false,
      options: { userArguments: args, compilerOptions: { executorRequest: true }, filters: { execute: true }, executeParameters: { args: [], stdin: "" }, tools: [], libraries: [] }
    }, "Compiler Explorer");
    const build = text(r.buildResult?.stderr);
    if (!r.didExecute) return { compile: build || text(r.stderr) || "Compiler Explorer couldn't run this program." };
    return { stdout: text(r.stdout), stderr: text(r.stderr) };
  }

  const inPage = () => typeof window !== "undefined" && !!window.claude?.use;   // the claude.ai page can't call other sites or hold the C++ compiler
  // Where a run happens, or why it can't: "page", "remote" or "none"
  const place = (lang, id) => inPage() && (lang !== "py" || id === THREADS) ? "none" : lang === "rs" || id === THREADS ? "remote" : "page";

  async function run(lang, id, code, note) {
    let r, t = performance.now();
    if (place(lang, id) === "remote") {
      note(lang === "rs" ? "Compiling on the Rust Playground" : "Running on Compiler Explorer");
      if (lang === "rs") {
        const a = await post("https://play.rust-lang.org/execute", { channel: "stable", mode: "debug", edition: "2024", crateType: "bin", tests: false, backtrace: false, code: program("rs", id, code) }, "the Rust Playground");
        r = !a.success && !(a.stdout || "").includes("\x02") ? { compile: a.stderr } : { stdout: a.stdout, stderr: "" };
      } else {
        const source = program(lang, id, code);
        r = await godbolt(lang, lang === "cpp" ? source.replace('#include "report.h"', CPP_REPORT.replace("#pragma once\n", "")) : source);
      }
    } else if (lang === "py") {
      r = await ask("py", { code, test: PROBLEMS[id].test.py }, note, 10);
    } else {
      const built = await ask("cpp", { source: program("cpp", id, code), report: CPP_REPORT }, note, 90);
      if (built.compile) r = built;
      else {
        note("Running the tests"); t = performance.now();
        r = await ask("wasi", { wasm: built.wasm }, note, 10);
      }
    }
    if (r.compile) return { compile: r.compile.replace(/\x1b\[[\d;]*m/g, ""), cases: [], output: "" };
    const seen = read(r.stdout || "");
    if (r.crash || seen.open) seen.cases.push({ ok: false, call: seen.open || "", got: "", want: "", error: r.crash || "The program stopped here." });
    return { ...seen, output: [seen.output, (r.stderr || "").trim()].filter(Boolean).join("\n"), ms: r.ms ?? Math.round(performance.now() - t) };
  }
  function stop() {
    if (abort) abort.abort();
    if (active) kill(active, "Stopped.");
  }
  return { run, stop, place, program, read, CPP_REPORT };
})();
if (typeof module !== "undefined") module.exports = Runner;
