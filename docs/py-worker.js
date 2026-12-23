// Python in the browser. Runs each statement of tests() on its own, so one failure doesn't hide the rest.
import { loadPyodide } from "./vendor/pyodide/pyodide.mjs";
const DRIVER = `
import ast, json, sys, traceback

def _where(tb):
    line = None
    while tb:
        if tb.tb_frame.f_code.co_filename == "solution.py":
            line = tb.tb_lineno
        tb = tb.tb_next
    return f"line {line}: " if line else ""

def _short(v):
    s = repr(v)
    return s if len(s) < 400 else s[:400] + "..."

def _run(code, test):
    ns = {"__name__": "solution"}
    cases = []
    try:
        exec(compile(code, "solution.py", "exec"), ns)
    except SyntaxError as e:
        return json.dumps({"compile": f"solution.py:{e.lineno}: {type(e).__name__}: {e.msg}"})
    except BaseException as e:
        return json.dumps({"compile": "".join(traceback.format_exception(e)[2:])})
    body = ast.parse(test).body[0].body
    for node in body:
        checks = any(isinstance(n, ast.Assert) for n in ast.walk(node))
        src = ast.unparse(node).removeprefix("assert ")
        case = {"ok": True, "call": src if len(src) < 300 else src[:300] + "...", "got": "", "want": "", "error": ""}
        try:
            t = getattr(node, "test", None) if isinstance(node, ast.Assert) else None
            if isinstance(t, ast.Compare) and len(t.ops) == 1:
                ns["_a"] = eval(compile(ast.Expression(t.left), "tests.py", "eval"), ns)
                ns["_b"] = eval(compile(ast.Expression(t.comparators[0]), "tests.py", "eval"), ns)
                case["call"] = ast.unparse(t.left)
                flip = ast.Compare(ast.Name("_a", ast.Load()), t.ops, [ast.Name("_b", ast.Load())])
                case["ok"] = bool(eval(compile(ast.fix_missing_locations(ast.Expression(flip)), "tests.py", "eval"), ns))
                case["got"], case["want"] = _short(ns["_a"]), _short(ns["_b"])
            else:
                exec(compile(ast.Module([node], []), "tests.py", "exec"), ns)
        except NotImplementedError:
            case.update(ok=False, error="Not written yet.")
        except AssertionError as e:
            case.update(ok=False, error=str(e) or "This check was false.")
        except BaseException as e:
            case.update(ok=False, error=f"{_where(e.__traceback__)}{type(e).__name__}: {e}")
        if checks or not case["ok"]:
            cases.append(case)
    return json.dumps({"cases": cases})
`;
let ready = null, lines = [];
const put = s => { if (lines.length < 2000) lines.push(s); };
// Python's standard library is stored as a JSON file of { path: source }. Python reads it from a zip, so make one here, uncompressed.
const CRC = Uint32Array.from({ length: 256 }, (_, n) => { for (let i = 0; i < 8; i++) n = n & 1 ? 0xedb88320 ^ (n >>> 1) : n >>> 1; return n; });
function zip(files) {
  const enc = new TextEncoder(), parts = [], index = [];
  let at = 0;
  for (const [path, text] of Object.entries(files)) {
    const name = enc.encode(path), body = enc.encode(text);
    let crc = -1;
    for (const b of body) crc = CRC[(crc ^ b) & 255] ^ (crc >>> 8);
    // the fields that the local header and the index entry share: version, flags (UTF-8 names), method, time, date, crc, sizes, name length
    const common = new DataView(new ArrayBuffer(26));
    [[0, 20], [2, 0x800], [8, 0x5c21], [22, name.length]].forEach(([o, v]) => common.setUint16(o, v, true));
    [[10, ~crc >>> 0], [14, body.length], [18, body.length]].forEach(([o, v]) => common.setUint32(o, v, true));
    const tail = new DataView(new ArrayBuffer(14));
    tail.setUint32(10, at, true);
    parts.push(Uint8Array.of(80, 75, 3, 4), common, name, body);
    index.push(Uint8Array.of(80, 75, 1, 2, 20, 0), common, tail, name);
    at += 30 + name.length + body.length;
  }
  const size = index.reduce((s, p) => s + p.byteLength, 0), n = Object.keys(files).length, end = new DataView(new ArrayBuffer(22));
  [[0, 0x06054b50], [12, size], [16, at]].forEach(([o, v]) => end.setUint32(o, v, true));
  [[8, n], [10, n]].forEach(([o, v]) => end.setUint16(o, v, true));
  return new Blob([...parts, ...index, end]);
}
async function load(id) {
  postMessage({ id, note: "Loading Python (first time only)" });
  const lib = await fetch(new URL("./vendor/pyodide/python_stdlib.json", import.meta.url));
  if (!lib.ok) throw new Error(`the standard library didn't load (${lib.status})`);
  const py = await loadPyodide({ stdLibURL: URL.createObjectURL(zip(await lib.json())), stdout: put, stderr: put });
  py.runPython(DRIVER);
  return py;
}
onmessage = async ({ data: { id, code, test } }) => {
  try {
    const lib = await fetch(new URL("./vendor/pyodide/python_stdlib.json", import.meta.url));
  if (!lib.ok) throw new Error(`the standard library didn't load (${lib.status})`);
  const py = await (ready ||= load(id));
    postMessage({ id, note: "Running the tests" });
    postMessage({ id, started: true });
    lines = [];
    const t = performance.now();
    const r = JSON.parse(py.globals.get("_run")(code, test));
    const ms = Math.round(performance.now() - t);
    // hand back the same report lines that the compiled languages print
    const rows = (r.cases || []).map(c => "\x02" + [c.ok ? "P" : c.error ? "X" : "F", c.call, c.error || c.got, c.want].map(x => String(x).replace(/\n/g, " ")).join("\x1f"));
    postMessage({ id, compile: r.compile, stdout: [...lines, ...rows].join("\n"), ms });
  } catch (e) { ready = null; postMessage({ id, error: "Python couldn't start: " + (e.message || e) }); }
};
