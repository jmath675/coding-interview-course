{
const $ = s => document.querySelector(s), view = $("#view");
const esc = s => String(s).replace(/[&<>"']/g, c => "&#" + c.charCodeAt(0) + ";");
const byId = Object.fromEntries(LESSONS.map(l => [l.id, l]));
const COMPANY = { a: "Anthropic", g: "Google", o: "OpenAI" };
const KEY = "interview-course";

// ---------- saved state: this browser first, then the artifact's database ----------
// S.p[lessonId] = { g: last grade, n: clean streak, due: "yyyy-mm-dd", done: [LeetCode numbers], note, pass: ["a", "m", "b"] }
// S.c["05m-py"] = the reader's code for one problem in one language, kept only while it differs from the starter
// S.dirty holds the database document names still to be saved: "l05" for a lesson, "c05m-py" for code
let S = { p: {}, c: {}, dirty: {}, level: {}, lang: "py", co: "", timer: 0 };
try { S = { ...S, ...JSON.parse(localStorage.getItem(KEY) || "{}") }; } catch {}
S.dirty = Object.fromEntries(Object.entries(S.dirty).map(([k, v]) => [/^\d/.test(k) ? "l" + k : k, v]));   // names from the first version
const keep = () => { try { localStorage.setItem(KEY, JSON.stringify(S)); } catch {} };
const rec = id => S.p[id] ||= { g: "", n: 0, due: "", done: [], note: "" };
let mine = null, chain = Promise.resolve();
const waits = {};
function changed(name) {
  S.dirty[name] = Date.now(); keep();
  clearTimeout(waits[name]); waits[name] = setTimeout(() => push(name), 900);
}
function push(name) {
  if (!mine) return;
  const stamp = S.dirty[name], id = name.slice(1), code = name[0] === "c", doc = mine.doc(name);
  const body = code ? S.c[id] : JSON.parse(JSON.stringify(rec(id)));
  chain = chain.then(() => body === undefined ? doc.delete() : doc.set(code ? { src: body } : body)).then(() => {
    if (S.dirty[name] === stamp) { delete S.dirty[name]; keep(); }
  }).catch(() => {});                       // still marked dirty, so the next visit retries
}
async function connect() {
  if (!window.claude?.use) return;
  const [db, user] = await Promise.all([claude.use("db"), claude.use("user")]);
  const uid = db && user && await user.id();
  if (!uid) return;
  mine = db.collection("data/users/" + uid);
  let first = true;
  mine.onSnapshot(snap => {
    let news = false;
    for (const d of snap.docs) {
      const id = d.id.slice(1), code = d.id[0] === "c";
      if (S.dirty[d.id] || !(code ? PROBLEMS[id.split("-")[0]] : byId[id])) continue;
      const next = code ? String(d.data().src) : JSON.parse(JSON.stringify(d.data())), box = code ? S.c : S.p;
      if (JSON.stringify(next) !== JSON.stringify(box[id])) { box[id] = next; news = true; }
    }
    if (first && !snap.metadata.fromCache) { first = false; Object.keys(S.dirty).forEach(push); }
    if (news) { keep(); if (document.activeElement?.id !== "note" && !busy && !editor?.hasFocus()) draw(true); }
  }, () => { mine = null; });
}

// ---------- dates and review schedule ----------
const day = (add = 0) => { const d = new Date(); d.setDate(d.getDate() + add); return [d.getFullYear(), d.getMonth() + 1, d.getDate()].map(x => String(x).padStart(2, "0")).join("-"); };
const nice = s => { const [y, m, d] = s.split("-").map(Number); return new Date(y, m - 1, d).toLocaleDateString(undefined, { month: "short", day: "numeric" }); };
const GAPS = [3, 7, 21, 45];
function grade(id, g) {
  const r = rec(id);
  r.n = g === "clean" ? r.n + 1 : 0;
  r.g = g;
  r.due = day(g === "clean" ? GAPS[Math.min(r.n, GAPS.length) - 1] : g === "hint" ? 2 : 1);
  changed("l" + id); draw(true);
}
const isDue = id => S.p[id]?.due && S.p[id].due <= day();
const solved = id => ["clean", "hint"].includes(S.p[id]?.g);

// ---------- code ----------
const WORDS = {
  py: "def class return if else elif for while in not and or None True False from import as with try except continue nonlocal raise is lambda",
  cpp: "auto bool break catch char class const constexpr continue default else explicit false for if int long mutable nullptr operator private public return size_t static struct template throw true try using void while optional string vector",
  rs: "as break const continue else enum false fn for if impl in let loop match mut pub ref return self Self struct trait true type use where while move Some None Ok Err Option Vec String usize"
};
function paint(src, lang) {
  const words = new Set(WORDS[lang].split(" "));
  const comment = lang === "py" ? "#[^\\n]*|\"\"\"[\\s\\S]*?\"\"\"" : "\\/\\/[^\\n]*";
  const re = new RegExp(`(${comment})|("(?:[^"\\\\\\n]|\\\\.)*"|b?'(?:[^'\\\\\\n]|\\\\.)')|([A-Za-z_]\\w*)|([\\s\\S])`, "g");
  return src.replace(re, (all, c, s, w) => c ? `<span class="cm-comment">${esc(c)}</span>` : s ? `<span class="cm-string">${esc(s)}</span>` : w ? (words.has(w) ? `<span class="cm-keyword">${w}</span>` : w) : esc(all));
}
const block = (src, lang) => `<div class="code"><div class="bar"><span class="file">${FILE[lang]}</span><button class="plain" data-copy>Copy</button><button class="plain" data-use>Put in editor</button></div><pre tabindex="0" class="cm-s-default">${paint(src, lang)}</pre></div>`;

// ---------- problems ----------
const FILE = { py: "solution.py", cpp: "solution.cpp", rs: "solution.rs" };
const REPO = "https://github.com/jmath675/coding-interview-course";
const SITE = "https://jmath675.github.io/coding-interview-course/";
const LEVELS = [["a", "Warm-up"], ["m", "Core"], ["b", "Stretch"]];
const RANK = { Easy: 1, Medium: 2, Hard: 3 };
const CORE = { "15": "Hard", "17": "Hard", "08": "Hard", "12": "Hard", "13": "Hard" };
const passed = (id, k) => !!S.p[id]?.pass?.includes(k);
// The core problem's text lives with its lesson. The other two are in problems.js.
function problem(l, k) {
  const p = PROBLEMS[l.id + k];
  return k === "m" ? { level: CORE[l.id] || "Medium", title: l.pt, text: l.prob, ex: [l.ex], hints: l.hints, cx: l.cx, bugs: l.bugs, ...p } : p;
}
const pick = l => S.level[l.id] || "a";
const tongue = l => l.review && pick(l) === "m" ? "py" : S.lang;      // the code to repair in lesson 19 is Python only
const file = id => id.replace("m", "");

// ---------- views ----------
const bars = (n, label) => `<span class="sig" role="img" aria-label="${label}">${[1, 2, 3].map(i => `<i${i <= n ? ' class="on"' : ""}></i>`).join("")}</span>`;
function course() {
  const due = LESSONS.filter(l => isDue(l.id)), next = LESSONS.find(l => !solved(l.id));
  const n = LESSONS.filter(l => solved(l.id)).length;
  const cells = LESSONS.flatMap(l => LEVELS.map(([k]) => passed(l.id, k))), won = cells.filter(Boolean).length;
  const go = due[0] || next || LESSONS[0];
  const state = l => isDue(l.id) ? ["due", "Review today"] : solved(l.id) ? ["done", "Review " + nice(S.p[l.id].due)] : ["", l.mins + " min"];
  const pips = l => `<span class="pips" role="img" aria-label="${LEVELS.filter(([k]) => passed(l.id, k)).length} of 3 problems pass">${LEVELS.map(([k]) => `<i${passed(l.id, k) ? ' class="on"' : ""}></i>`).join("")}</span>`;
  return `<div class="band hero"><div class="in">
  <div class="top"><div><h1>Coding interview course</h1><p class="lede">Eight weeks, about eight hours a week, aimed at Anthropic, Google and OpenAI. ${n} of ${LESSONS.length} lessons solved, ${won} of ${cells.length} problems passing their tests.</p></div>
  <a class="go" href="#lesson-${go.id}">${due[0] ? "Review" : n ? "Next" : "Start"}: ${go.short}</a></div>
  <div class="track" role="img" aria-label="${won} of ${cells.length} problems pass">${cells.map(on => `<i${on ? ' class="on"' : ""}></i>`).join("")}</div>
  <div class="row" role="group" aria-label="Highlight lessons for a company"><span class="soft">Highlight core lessons for</span><div class="seg">${[["", "All"], ...Object.entries(COMPANY)].map(([k, v]) => `<button data-co="${k}" aria-pressed="${S.co === k}">${v}</button>`).join("")}</div></div>
  <div class="board">${WEEKS.map((w, i) => `<div class="wk"><b>Week ${i + 1}</b>${LESSONS.filter(l => l.w === i + 1).map(l => { const [c, t] = state(l); return `<div class="slot ${S.co && l.focus[S.co] < 3 ? "dim" : ""}"><a class="cell ${c}" href="#lesson-${l.id}">${l.short}<small>${t}</small>${pips(l)}</a></div>`; }).join("")}${i === 7 ? `<div class="slot"><a class="cell" href="#mocks">Mock loops<small>One per company</small></a></div>` : ""}</div>`).join("")}</div>
  </div></div>
  <div class="band"><div class="in"><h2>What each week is for</h2><div class="weeks">${WEEKS.map(([t, d], i) => `<div><h3><span>${i + 1}</span>${t}</h3><p>${d}</p></div>`).join("")}</div></div></div>
  <div class="band tint"><div class="in two"><div><h2>How to work through a lesson</h2><ol><li>Read the cue and the idea, then do the warm-up problem.</li><li>Start the timer and write the core problem in the editor, talking aloud. Take one hint at a time.</li><li>Trace an example by hand before you press Run. Some interviews don't let you run code.</li><li>Compare with the solution, then rate it honestly. The rating sets the date it comes back.</li><li>Come back for the stretch problem and the LeetCode list over the next few days, not the same evening.</li></ol></div>
  <div><h2>Which language to use</h2><p>Pick one language to interview in and stay with it. Do every lesson in that one, and use a second only for lessons 6, 15 and 17, where the differences teach you something.</p><ul><li><b>Python</b> is the safest default for all three companies. It is the shortest to write, and candidate reports for Anthropic mostly mention it.</li><li><b>C++</b> is a strong choice for Google and for systems roles, if you already write it daily.</li><li><b>Rust</b> shows depth, but it costs time on linked structures, and Google's prep guide doesn't list it. Confirm with your recruiter first.</li></ul></div></div></div>
  <div class="band"><div class="in"><h2>Where your code runs</h2>${Runner.place("cpp", "01m") === "none" ? `<div class="two"><div><h3>Python</h3><p class="soft">In your browser, on this page. The first run downloads about 20 MB.</p></div><div><h3>C++ and Rust</h3><p class="soft">In <a href="${SITE}" target="_blank" rel="noopener">the GitHub version of the course</a>. This page can't hold a C++ compiler or call an outside one. You can still write and save your code here.</p></div>` : `<div class="three"><div><h3>Python</h3><p class="soft">In your browser. The first run downloads about 13 MB.</p></div><div><h3>C++</h3><p class="soft">In your browser, compiled by Clang as C++20. The first run downloads about 26 MB. Exceptions are turned off, so use return values instead of throw.</p></div><div><h3>Rust</h3><p class="soft">On the public Rust Playground, so your code is sent there when you press Run.</p></div>`}</div></div></div>`;
}
function companies() {
  return `<div class="band hero"><div class="in"><h1>What each company tests</h1><p class="lede">Checked on December 22, 2026. "They say" comes from the company's own pages. "Candidates report" comes from interview sites and forums, so treat it as likely, not certain. Your recruiter's prep email beats both.</p></div></div>
  <div class="band"><div class="in">${COMPANIES.map(c => `<section class="co" id="${c.id}"><h2>${c.name}</h2><p>${c.head}</p><div class="two"><div class="says"><h3>They say</h3><ul>${c.official.map(x => `<li>${x}</li>`).join("")}</ul>${c.officialNote ? `<p class="soft stat">${c.officialNote}</p>` : ""}</div><div class="hear"><h3>Candidates report</h3><ul>${c.reports.map(x => `<li>${x}</li>`).join("")}</ul></div>
  <div><h3>If you only have two weeks</h3><p>Do these lessons first, in this order.</p><div class="path">${c.first.map(i => `<a href="#lesson-${i}">${byId[i].short}</a>`).join("")}</div></div><div><h3>Prepare as well</h3><p>${c.prep}</p></div></div>
  <div class="src soft"><span>Sources:</span>${c.src.map(([t, u]) => `<a href="${u}" target="_blank" rel="noopener">${t}</a>`).join("")}</div></section>`).join("")}</div></div>`;
}
function mocks() {
  return `<div class="band hero"><div class="in"><h1>Interview practice against the clock</h1><p class="lede">Run at least two full mock loops with another person before a real one. If nobody is free, record yourself and listen back.</p></div></div>
  <div class="band"><div class="in"><h2>How to spend 45 minutes</h2><div class="strip">${METHOD.map(([t, m], i) => `<div style="flex:${m} 1 0" class="${i === 3 ? "hot" : ""}"><b>${m} min</b>${t}</div>`).join("")}</div><div class="step">${METHOD.map(([t, , d]) => `<div><h3>${t}</h3><p>${d}</p></div>`).join("")}</div></div></div>
  <div class="band tint"><div class="in"><h2>One mock loop per company</h2><p class="soft">Round lengths follow candidate reports. Yours may differ.</p><div class="three">${COMPANIES.map(c => `<div class="card"><h3 style="margin-bottom:10px">${c.name}</h3>${c.loop.map(([t, m, d]) => `<div class="round"><div><b>${t}</b><p>${d}</p></div><button data-min="${m}" aria-label="Start ${m} minute timer for ${esc(t)}">${m} min</button></div>`).join("")}</div>`).join("")}</div></div></div>
  <div class="band"><div class="in two"><div><h2>Score yourself after each round</h2><ul><li><b>Problem solving.</b> Did you state a working approach before minute 14?</li><li><b>Code.</b> Would it run as written? Are the names and helpers clear?</li><li><b>Testing.</b> Did you find your own bugs before anyone pointed at them?</li><li><b>Communication.</b> Could a listener say why you made each choice?</li><li><b>Follow-ups.</b> Did the design bend, or did you start again?</li></ul><p class="soft stat">Below a yes on two or more, repeat the matching lesson before the next mock.</p></div>
  <div><h2>Telling your current-job story</h2><ul><li>Prepare six stories: impact, conflict, failure, ambiguity, a technical decision you reversed, and helping someone else.</li><li>Say "I" for what you did and "we" for the rest. Candidates lose credit by blurring the two.</li><li>Translate internal names. Say "our build system", not its codename, and give numbers for scale only if they are public.</li><li>Expect "why are you moving?" Answer with what you want to work on next, not what you want to get away from.</li><li>Don't share confidential work, and don't practise on your work laptop.</li></ul></div></div></div>`;
}
// The part of a lesson that changes with the level: statement, editor, hints and solution.
function solve(l) {
  const k = pick(l), p = problem(l, k), L = tongue(l), id = l.id + k;
  const cmd = { py: `python3 l${file(id)}_*.py`, cpp: `make l${file(id)}`, rs: `cargo test l${file(id)}_` }[L];
  return `<section><h2>Solve these, easiest first</h2>
  <div class="levels">${LEVELS.map(([x, name]) => { const q = problem(l, x); return `<button data-level="${x}" aria-pressed="${x === k}">${bars(RANK[q.level], q.level)}<span>${name}</span><span class="tick">${passed(l.id, x) ? "Passed" : ""}</span><small>${q.title}, ${q.level}</small></button>`; }).join("")}</div>
  <h3>${p.title}</h3><p style="margin-top:8px">${p.text}</p><div class="ex">${p.ex.map(esc).join("<br>")}</div>
  <div class="ide${full ? " full" : ""}" id="ide"><div class="bar"><span class="file" id="file">${FILE[L]}</span><button class="plain" data-min="${l.mins}" aria-label="Start ${l.mins} minute timer">${l.mins} min timer</button><button class="plain" id="reset">Reset</button><button class="plain" id="grow">${full ? "Shrink" : "Expand"}</button><button class="run" id="run">Run</button></div><div id="code"></div><div class="panel" id="panel" role="status"></div></div>
  <p class="soft stat">${L === "py" && S.lang !== "py" ? "This problem is in Python only. " : ""}Ctrl+Enter runs your code, and Esc then Tab leaves the editor. To use your own editor, clone <a href="${REPO}" target="_blank" rel="noopener">the repo</a> and run <code>${cmd}</code>.</p></section>
  <section><h2>Hints</h2>${p.hints.map((h, i) => `<details data-k="${id}h${i}"><summary>Hint ${i + 1}</summary><p>${h}</p></details>`).join("")}</section>
  <section><h2>Solution</h2><details data-k="${id}s"><summary>Show the ${p.bugs ? "bugs and the fixed" : LANGS[L]} code</summary><div>${p.bugs ? `<ol>${p.bugs.map(b => `<li>${esc(b)}</li>`).join("")}</ol>` : ""}${block(p.code[L], L)}<p>${p.cx}.</p></div></details></section>`;
}
function lesson(l) {
  const r = S.p[l.id] || { done: [] }, i = LESSONS.indexOf(l);
  const prev = LESSONS[i - 1], next = LESSONS[i + 1], done = new Set(r.done);
  const list = [...l.practice].sort((a, b) => RANK[a[3]] - RANK[b[3]]);
  return `<div class="band hero"><div class="in"><p class="soft">Week ${l.w}, lesson ${i + 1} of ${LESSONS.length}</p><h1>${l.t}</h1></div></div>
  <div class="band"><div class="in lesson"><div>
  <section><h2>When to reach for it</h2><p>${l.cue}</p></section>
  <section><h2>The idea</h2>${l.idea.map(x => `<p>${x}</p>`).join("")}</section>
  ${solve(l)}
  <section><h2>In ${LANGS[S.lang]}</h2><p>${esc(l.notes[S.lang])}</p></section>
  <section><h2>Follow-ups they may ask</h2>${l.follow.map(([q, a], i) => `<details data-k="${l.id}f${i}"><summary>${esc(q)}</summary><p>${esc(a)}</p></details>`).join("")}</section>
  ${l.extra ? `<section><h2>Go further</h2><p>${l.extra}</p></section>` : ""}
  <div class="pn">${prev ? `<a href="#lesson-${prev.id}">Previous: ${prev.short}</a>` : "<span></span>"}${next ? `<a href="#lesson-${next.id}">Next: ${next.short}</a>` : `<a href="#mocks">Next: mock loops</a>`}</div>
  </div><aside>
  <div><h3>How did it go?</h3><div class="row rate">${[["clean", "Solved it"], ["hint", "Needed a hint"], ["miss", "Didn't solve it"]].map(([k, t]) => `<button data-g="${k}" aria-pressed="${r.g === k}">${t}</button>`).join("")}</div><p class="stat soft" role="status">${r.due ? (isDue(l.id) ? "Due for review today." : `Comes back on ${nice(r.due)}.`) : "Rate the core problem. Your answer sets the review date."}</p></div>
  <div><h3>How much it matters</h3><div class="fo">${Object.entries(COMPANY).map(([k, v]) => `<div><span>${v}</span><span class="meter" role="img" aria-label="${["", "low", "useful", "core"][l.focus[k]]}">${[1, 2, 3].map(x => `<i${x <= l.focus[k] ? ' class="on"' : ""}></i>`).join("")}</span></div>`).join("")}</div><p class="stat soft">A judgement based on the sources on the Companies page.</p></div>
  <div><h3>More on LeetCode</h3><ul class="pr">${list.map(([n, t, s, d]) => `<li><label><input type="checkbox" id="p${n}" data-p="${n}" ${done.has(n) ? "checked" : ""}><a href="https://leetcode.com/problems/${s}/" target="_blank" rel="noopener">${t}</a><small>${d}</small></label></li>`).join("")}</ul></div>
  <div><h3><label for="note">Notes</label></h3><textarea id="note" placeholder="What tripped you up?">${esc(r.note || "")}</textarea></div>
  </aside></div></div>`;
}

// ---------- editor ----------
// One CodeMirror document per problem and language, so undo and the cursor survive a redraw.
const docs = {}, results = {};
let editor = null, busy = null, full = false;
const now = () => { const l = byId[here()]; if (!l) return null; const id = l.id + pick(l), L = tongue(l); return { l, k: pick(l), id, L, key: id + "-" + L, stub: PROBLEMS[id].stub[L] }; };
function mount() {
  editor?.swapDoc(CodeMirror.Doc(""));     // lets the old document move to the new editor
  editor = null;
  const at = now(); if (!at) return;
  editor = CodeMirror($("#code"), {
    lineNumbers: true, indentUnit: 4, matchBrackets: true, autoCloseBrackets: true, styleActiveLine: true, lineWrapping: false,
    extraKeys: {
      "Ctrl-Enter": go, "Cmd-Enter": go, "Ctrl-/": "toggleComment", "Cmd-/": "toggleComment", "Shift-Tab": "indentLess",
      Tab: cm => cm.somethingSelected() ? cm.indentSelection("add") : cm.execCommand("insertSoftTab"),
      Esc: () => full ? grow() : $("#run").focus()
    }
  });
  editor.getInputField().setAttribute("aria-label", "Code editor");
  const want = S.c[at.key] ?? at.stub, doc = docs[at.key] ||= CodeMirror.Doc(want, { py: "python", cpp: "text/x-c++src", rs: "rust" }[at.L]);
  if (doc.getValue() !== want) doc.setValue(want);
  editor.swapDoc(doc);
  editor.on("change", () => {
    const src = editor.getValue();
    if (src === at.stub) delete S.c[at.key]; else S.c[at.key] = src;
    changed("c" + at.key); edited(at); unmark();
  });
  edited(at); panel();
}
const edited = at => $("#file").classList.toggle("edited", at.key in S.c);
const unmark = () => editor.eachLine(h => { editor.removeLineClass(h, "text", "err"); });
// Line numbers in the reader's own file that a compiler or a crash points at.
function lines(r, L) {
  const all = (s, re) => [...s.matchAll(re)].map(m => +m[1]);
  if (r.compile) return L === "cpp" ? all(r.compile, /solution\.cpp:(\d+)(?::\d+)?: (?:fatal )?error/g) : L === "rs" ? all(r.compile, /^error[^\n]*\n\s*--> src\/main\.rs:(\d+)/gm) : all(r.compile, /(?:line |solution\.py:)(\d+)/g).slice(-1);
  return r.cases.flatMap(c => all(c.error, /line (\d+)/g).slice(-1));
}
function report(r) {
  if (r.compile) return `<p><b>It doesn't ${r.lang === "py" ? "parse" : "compile"} yet.</b></p><pre tabindex="0">${esc(r.compile.trim())}</pre>`;
  const won = r.cases.filter(c => c.ok).length, bad = r.cases.filter(c => !c.ok);
  return `<div class="leds"><b>${!r.cases.length ? "No tests ran" : bad.length ? `${won} of ${r.cases.length} tests pass` : `All ${won} tests pass`}</b>${r.cases.map(c => `<i${c.ok ? ' class="on"' : ""}></i>`).join("")}${r.ms !== undefined ? `<span class="soft">${r.ms} ms</span>` : ""}</div>
  ${bad.slice(0, 6).map(c => `<div class="fail">${esc(c.call)}${c.error ? `<dl><dt>Error</dt><dd class="got">${esc(c.error)}</dd></dl>` : c.want ? `<dl><dt>Got</dt><dd class="got">${esc(c.got)}</dd><dt>Expected</dt><dd class="want">${esc(c.want)}</dd></dl>` : `<dl><dt>Result</dt><dd class="got">This should be true</dd></dl>`}</div>`).join("")}
  ${bad.length > 6 ? `<p class="soft">${bad.length - 6} more failing.</p>` : ""}${r.output ? `<p class="soft">Printed output</p><pre tabindex="0">${esc(r.output)}</pre>` : ""}`;
}
const IDLE = {
  py: "Python runs in your browser. The first run downloads it, which can take a few seconds.",
  cpp: "Clang compiles your code in your browser. The first run downloads about 26 MB, and each compile takes a few seconds.",
  rs: "Press Run to send this code to the public Rust Playground, which compiles and runs it."
};
function panel() {
  const at = now(); if (!at || !editor) return;
  const box = $("#panel"), run = $("#run"), r = results[at.key], place = Runner.place(at.L, at.id);
  run.textContent = busy ? "Stop" : "Run"; run.hidden = place === "none";
  if (place === "none") box.innerHTML = `<p>${at.id === "17m" ? "This problem needs real threads, which this page doesn't have." : at.L === "rs" ? "Rust can't run on this page, because it needs an outside compiler." : "C++ can't run on this page, because the compiler is too large for it."} Copy your code and run it in <a href="${SITE}#lesson-${at.l.id}" target="_blank" rel="noopener">the GitHub version of this lesson</a>.</p>`;
  else if (busy) box.innerHTML = `<p>${esc(busy.text)}</p><div class="load${busy.share === undefined ? " idle" : ""}"><i${busy.share === undefined ? "" : ` style="width:${Math.round(busy.share * 100)}%"`}></i></div>`;
  else if (r) { box.innerHTML = r.failed ? `<p>${esc(r.failed)}</p>` : report(r); if (r.src === editor.getValue() && !r.failed) lines(r, at.L).forEach(n => editor.addLineClass(n - 1, "text", "err")); }
  else box.innerHTML = `<p class="soft">${place === "remote" && at.L !== "rs" ? "This problem needs real threads, so Run sends your code to Compiler Explorer (godbolt.org)." : IDLE[at.L]}</p>`;
}
async function go() {
  const at = now();
  if (busy) return Runner.stop();
  if (!at || Runner.place(at.L, at.id) === "none") return;
  const src = editor.getValue(), mine = busy = { text: "Starting" };
  unmark(); panel();
  let r;
  try { r = await Runner.run(at.L, at.id, src, (text, share) => { mine.text = text; mine.share = share; panel(); }); }
  catch (e) { r = { failed: e.message }; }
  busy = null;
  if (r.failed !== "Stopped.") results[at.key] = { ...r, src, lang: at.L };
  const all = r.cases?.length && r.cases.every(c => c.ok);
  if (all && !passed(at.l.id, at.k)) {
    const p = rec(at.l.id); p.pass = [...(p.pass || []), at.k]; changed("l" + at.l.id);
    if (here() === at.l.id) return draw(true);
  }
  panel();
}
function grow() {
  full = !full;
  $("#ide").classList.toggle("full", full); $("#grow").textContent = full ? "Shrink" : "Expand";
  document.body.style.overflow = full ? "hidden" : ""; editor.refresh(); editor.focus();
}

let shown = "";
function draw(stay) {
  const h = location.hash.slice(1), l = byId[h.replace("lesson-", "")];
  if (shown !== h) { if (busy) Runner.stop(); full = false; document.body.style.overflow = ""; }
  const open = new Set(stay ? [...view.querySelectorAll("details[open]")].map(d => d.dataset.k) : []), y = scrollY, typing = editor?.hasFocus();
  view.innerHTML = l ? lesson(l) : h === "companies" ? companies() : h === "mocks" ? mocks() : course();
  mount();
  if (stay) { view.querySelectorAll("details").forEach(d => d.open = open.has(d.dataset.k)); scrollTo(0, y); if (typing) editor?.focus(); }
  else if (shown !== h) scrollTo(0, 0);
  shown = h;
  document.querySelectorAll("nav a").forEach(a => { const on = a.hash === "#" + h || (a.hash === "#course" && h !== "companies" && h !== "mocks"); on ? a.setAttribute("aria-current", "page") : a.removeAttribute("aria-current"); });
  $("#langs").innerHTML = Object.entries(LANGS).map(([k, v]) => `<button data-lang="${k}" aria-pressed="${S.lang === k}">${v}</button>`).join("");
}
const here = () => location.hash.replace("#lesson-", "");

// ---------- timer ----------
function tick() {
  const left = Math.ceil((S.timer - Date.now()) / 1000);
  $("#timer").hidden = !S.timer;
  if (S.timer) $("#tleft").textContent = left > 0 ? `${Math.floor(left / 60)}:${String(left % 60).padStart(2, "0")}` : "Time is up";
}
setInterval(tick, 500);

// ---------- events ----------
document.addEventListener("click", async e => {
  const b = e.target.closest("button"); if (!b) return;
  const d = b.dataset, focus = sel => $(sel)?.focus();
  if (d.lang) { if (busy) Runner.stop(); S.lang = d.lang; keep(); draw(true); focus(`[data-lang=${d.lang}]`); }
  else if ("co" in d) { S.co = d.co; keep(); draw(true); focus(`[data-co="${d.co}"]`); }
  else if (d.level) { if (busy) Runner.stop(); S.level[here()] = d.level; keep(); draw(true); focus(`[data-level=${d.level}]`); }
  else if (b.id === "run") go();
  else if (b.id === "grow") grow();
  else if (b.id === "reset") { editor.setValue(now().stub); editor.focus(); }
  else if ("use" in d) { const at = now(); editor.setValue(PROBLEMS[at.id].code[at.L]); $("#ide").scrollIntoView({ block: "center" }); editor.focus(); }
  else if (d.g) { grade(here(), d.g); focus(`[data-g=${d.g}]`); }
  else if (d.min) { S.timer = Date.now() + d.min * 60000; keep(); tick(); }
  else if (b.id === "tstop") { S.timer = 0; keep(); tick(); }
  else if ("copy" in d) {
    try { await navigator.clipboard.writeText(b.closest(".code").querySelector("pre").textContent); b.textContent = "Copied"; }
    catch { b.textContent = "Select and copy"; }
    setTimeout(() => b.textContent = "Copy", 1500);
  }
});
document.addEventListener("change", e => {
  const n = +e.target.dataset.p; if (!n) return;
  const r = rec(here()), s = new Set(r.done); e.target.checked ? s.add(n) : s.delete(n);
  r.done = [...s]; changed("l" + here());
});
document.addEventListener("input", e => { if (e.target.id === "note") { rec(here()).note = e.target.value; changed("l" + here()); } });
addEventListener("hashchange", () => draw());
draw(); tick(); connect().catch(() => {});
}
