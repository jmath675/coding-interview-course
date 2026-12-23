{
const $ = s => document.querySelector(s), view = $("#view");
const esc = s => String(s).replace(/[&<>"']/g, c => "&#" + c.charCodeAt(0) + ";");
const byId = Object.fromEntries(LESSONS.map(l => [l.id, l]));
const COMPANY = { a: "Anthropic", g: "Google", o: "OpenAI" };
const KEY = "interview-course";

// ---------- saved state: this browser first, then the artifact's database ----------
// S.p[lessonId] = { g: last grade, n: clean streak, due: "yyyy-mm-dd", done: [problem numbers], note }
let S = { p: {}, dirty: {}, lang: "py", co: "", timer: 0 };
try { S = { ...S, ...JSON.parse(localStorage.getItem(KEY) || "{}") }; } catch {}
const keep = () => { try { localStorage.setItem(KEY, JSON.stringify(S)); } catch {} };
const rec = id => S.p[id] ||= { g: "", n: 0, due: "", done: [], note: "" };
let mine = null, chain = Promise.resolve();
const waits = {};
function changed(id) {
  S.dirty[id] = Date.now(); keep();
  clearTimeout(waits[id]); waits[id] = setTimeout(() => push(id), 700);
}
function push(id) {
  if (!mine) return;
  const stamp = S.dirty[id], body = JSON.parse(JSON.stringify(rec(id)));
  chain = chain.then(() => mine.doc("l" + id).set(body)).then(() => {
    if (S.dirty[id] === stamp) { delete S.dirty[id]; keep(); }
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
      const id = d.id.slice(1);
      if (!byId[id] || S.dirty[id]) continue;
      const next = JSON.stringify(d.data());
      if (next !== JSON.stringify(S.p[id])) { S.p[id] = JSON.parse(next); news = true; }
    }
    if (first && !snap.metadata.fromCache) { first = false; Object.keys(S.dirty).forEach(push); }
    if (news) { keep(); if (document.activeElement?.id !== "note") draw(true); }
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
  changed(id); draw(true);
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
  return src.replace(re, (all, c, s, w) => c ? `<i>${esc(c)}</i>` : s ? `<u>${esc(s)}</u>` : w ? (words.has(w) ? `<b>${w}</b>` : w) : esc(all));
}
const block = (src, lang, label) => `<div class="code"><div class="bar"><span>${label}</span><button data-copy>Copy</button></div><pre tabindex="0">${paint(src, lang)}</pre></div>`;

// ---------- views ----------
function course() {
  const due = LESSONS.filter(l => isDue(l.id)), next = LESSONS.find(l => !solved(l.id));
  const n = LESSONS.filter(l => solved(l.id)).length;
  const probs = LESSONS.reduce((s, l) => s + (S.p[l.id]?.done?.length || 0), 0), all = LESSONS.reduce((s, l) => s + l.practice.length, 0);
  const go = due[0] || next || LESSONS[0];
  const state = l => isDue(l.id) ? ["due", "Review today"] : solved(l.id) ? ["done", "Review " + nice(S.p[l.id].due)] : ["", l.mins + " min"];
  return `<div class="band blue"><div class="in">
  <div class="top"><div><h1>Coding interview course</h1><p>Eight weeks, about eight hours a week, aimed at Anthropic, Google and OpenAI. ${n} of ${LESSONS.length} lessons solved, ${probs} of ${all} practice problems done.</p></div>
  <a class="go" href="#lesson-${go.id}">${due[0] ? "Review" : n ? "Next" : "Start"}: ${go.short}</a></div>
  <div class="row" role="group" aria-label="Highlight lessons for a company"><span>Highlight core lessons for</span>${[["", "All"], ...Object.entries(COMPANY)].map(([k, v]) => `<button class="q" data-co="${k}" aria-pressed="${S.co === k}">${v}</button>`).join("")}</div>
  <div class="board">${WEEKS.map((w, i) => `<div class="wk"><b>Week ${i + 1}</b>${LESSONS.filter(l => l.w === i + 1).map(l => { const [c, t] = state(l); return `<a class="cell ${c} ${S.co && l.focus[S.co] < 3 ? "dim" : ""}" href="#lesson-${l.id}">${l.short}<span>${t}</span></a>`; }).join("")}${i === 7 ? `<a class="cell" href="#mocks">Mock loops<span>One per company</span></a>` : ""}</div>`).join("")}</div>
  </div></div>
  <div class="band"><div class="in"><h2>What each week is for</h2><div class="weeks">${WEEKS.map(([t, d], i) => `<div><h3>${i + 1}. ${t}</h3><p>${d}</p></div>`).join("")}</div></div></div>
  <div class="band tint"><div class="in two"><div><h2>How to work through a lesson</h2><ol><li>Read the cue and the idea. Close them.</li><li>Start the timer and solve the problem in the practice kit, talking aloud. Take one hint at a time.</li><li>Run the tests, then compare with the solution. Rewrite anything you would be unhappy to defend.</li><li>Rate it honestly. The rating sets the date it comes back.</li><li>Do at least three practice problems over the next few days, not the same evening.</li></ol></div>
  <div><h2>Which language to use</h2><p>Pick one language to interview in and stay with it. Do every lesson in that one, and use a second only for lessons 6, 15 and 17, where the differences teach you something.</p><ul><li><b>Python</b> is the safest default for all three companies. It is the shortest to write, and candidate reports for Anthropic mostly mention it.</li><li><b>C++</b> is a strong choice for Google and for systems roles, if you already write it daily.</li><li><b>Rust</b> shows depth, but it costs time on linked structures, and Google's prep guide doesn't list it. Confirm with your recruiter first.</li></ul></div></div></div>`;
}
function companies() {
  return `<div class="band blue"><div class="in"><h1>What each company tests</h1><p style="margin-top:12px;color:#cfd9f5">Checked on December 22, 2026. "They say" comes from the company's own pages. "Candidates report" comes from interview sites and forums, so treat it as likely, not certain. Your recruiter's prep email beats both.</p></div></div>
  <div class="band"><div class="in">${COMPANIES.map(c => `<section class="co" id="${c.id}"><h2>${c.name}</h2><p>${c.head}</p><div class="two"><div><h3>They say</h3><ul>${c.official.map(x => `<li>${x}</li>`).join("")}</ul>${c.officialNote ? `<p class="soft stat">${c.officialNote}</p>` : ""}</div><div><h3>Candidates report</h3><ul>${c.reports.map(x => `<li>${x}</li>`).join("")}</ul></div>
  <div><h3>If you only have two weeks</h3><p>Do these lessons first, in this order.</p><div class="row">${c.first.map(i => `<a href="#lesson-${i}">${byId[i].short}</a>`).join("<span aria-hidden=true>·</span>")}</div></div><div><h3>Prepare as well</h3><p>${c.prep}</p></div></div>
  <div class="src soft" style="margin-top:20px"><span>Sources:</span>${c.src.map(([t, u]) => `<a href="${u}" target="_blank" rel="noopener">${t}</a>`).join("")}</div></section>`).join("")}</div></div>`;
}
function mocks() {
  return `<div class="band blue"><div class="in"><h1>Interview practice against the clock</h1><p style="margin-top:12px;color:#cfd9f5">Run at least two full mock loops with another person before a real one. If nobody is free, record yourself and listen back.</p></div></div>
  <div class="band"><div class="in"><h2>How to spend 45 minutes</h2><div class="strip">${METHOD.map(([t, m], i) => `<div style="flex:${m} 1 0" class="${i === 3 ? "hot" : ""}"><b>${m} min</b>${t}</div>`).join("")}</div><div class="step">${METHOD.map(([t, , d]) => `<div><h3>${t}</h3><p>${d}</p></div>`).join("")}</div></div></div>
  <div class="band tint"><div class="in"><h2>One mock loop per company</h2><p class="soft">Round lengths follow candidate reports. Yours may differ.</p><div class="three">${COMPANIES.map(c => `<div><h3 style="margin-bottom:10px">${c.name}</h3>${c.loop.map(([t, m, d]) => `<div class="round"><div><b>${t}</b><p>${d}</p></div><button data-min="${m}" aria-label="Start ${m} minute timer for ${esc(t)}">${m} min</button></div>`).join("")}</div>`).join("")}</div></div></div>
  <div class="band"><div class="in two"><div><h2>Score yourself after each round</h2><ul><li><b>Problem solving.</b> Did you state a working approach before minute 14?</li><li><b>Code.</b> Would it run as written? Are the names and helpers clear?</li><li><b>Testing.</b> Did you find your own bugs before anyone pointed at them?</li><li><b>Communication.</b> Could a listener say why you made each choice?</li><li><b>Follow-ups.</b> Did the design bend, or did you start again?</li></ul><p class="soft stat">Below a yes on two or more, repeat the matching lesson before the next mock.</p></div>
  <div><h2>Telling your current-job story</h2><ul><li>Prepare six stories: impact, conflict, failure, ambiguity, a technical decision you reversed, and helping someone else.</li><li>Say "I" for what you did and "we" for the rest. Candidates lose credit by blurring the two.</li><li>Translate internal names. Say "our build system", not its codename, and give numbers for scale only if they are public.</li><li>Expect "why are you moving?" Answer with what you want to work on next, not what you want to get away from.</li><li>Don't share confidential work, and don't practise on your work laptop.</li></ul></div></div></div>`;
}
function lesson(l) {
  const r = S.p[l.id] || { done: [] }, i = LESSONS.indexOf(l), L = l.review ? "py" : S.lang, code = CODE[l.id];
  const run = { py: `python3 l${l.id}_*.py`, cpp: `make l${l.id}`, rs: `cargo test l${l.id}` }[L];
  const prev = LESSONS[i - 1], next = LESSONS[i + 1], done = new Set(r.done);
  return `<div class="band blue"><div class="in"><p style="color:#cfd9f5;margin-bottom:8px">Week ${l.w}, lesson ${i + 1} of ${LESSONS.length}</p><h1>${l.t}</h1></div></div>
  <div class="band"><div class="in lesson"><div>
  <section><h2>When to reach for it</h2><p>${l.cue}</p></section>
  <section><h2>The idea</h2>${l.idea.map(x => `<p>${x}</p>`).join("")}</section>
  <section><h2>${l.review ? "Find the bugs" : "Solve this"}</h2><p>${l.prob}</p><div class="ex">${esc(l.ex)}</div>
  ${block(code.stub[L], L, l.review ? "Python, with bugs" : "Starting point in " + LANGS[L])}
  <div class="row"><button data-min="${l.mins}">Start ${l.mins} minute timer</button><span class="soft">Test it in the kit with <code>${run}</code></span></div></section>
  <section><h2>Hints</h2>${l.hints.map((h, k) => `<details><summary>Hint ${k + 1}</summary><p>${h}</p></details>`).join("")}</section>
  <section><h2>Solution</h2><details id="sol"><summary>Show the ${l.review ? "bugs and the fixed" : LANGS[L]} code</summary><div>${l.bugs ? `<ol>${l.bugs.map(b => `<li>${esc(b)}</li>`).join("")}</ol>` : ""}${block(code[L], L, LANGS[L])}<p>${l.cx}.</p></div></details></section>
  <section><h2>In ${LANGS[S.lang]}</h2><p>${esc(l.notes[S.lang])}</p></section>
  <section><h2>Follow-ups they may ask</h2>${l.follow.map(([q, a]) => `<details><summary>${esc(q)}</summary><p>${esc(a)}</p></details>`).join("")}</section>
  ${l.extra ? `<section><h2>Go further</h2><p>${l.extra}</p></section>` : ""}
  <div class="pn">${prev ? `<a href="#lesson-${prev.id}">Previous: ${prev.short}</a>` : "<span></span>"}${next ? `<a href="#lesson-${next.id}">Next: ${next.short}</a>` : `<a href="#mocks">Next: mock loops</a>`}</div>
  </div><aside>
  <div><h3>How did it go?</h3><div class="row">${[["clean", "Solved it"], ["hint", "Needed a hint"], ["miss", "Didn't solve it"]].map(([k, t]) => `<button class="q" data-g="${k}" aria-pressed="${r.g === k}">${t}</button>`).join("")}</div><p class="stat soft" role="status">${r.due ? (isDue(l.id) ? "Due for review today." : `Comes back on ${nice(r.due)}.`) : "Your answer sets the review date."}</p></div>
  <div><h3>How much it matters</h3><div class="fo">${Object.entries(COMPANY).map(([k, v]) => `<div><span>${v}</span><span class="meter" role="img" aria-label="${["", "low", "useful", "core"][l.focus[k]]}"><i style="width:${[0, 25, 60, 100][l.focus[k]]}%"></i></span></div>`).join("")}</div><p class="stat soft">A judgement based on the sources on the Companies page.</p></div>
  <div><h3>Practice on LeetCode</h3><ul class="pr">${l.practice.map(([n, t, s, d]) => `<li><label><input type="checkbox" id="p${n}" data-p="${n}" ${done.has(n) ? "checked" : ""}><a href="https://leetcode.com/problems/${s}/" target="_blank" rel="noopener">${t}</a><small>${d}</small></label></li>`).join("")}</ul></div>
  <div><h3><label for="note">Notes</label></h3><textarea id="note" placeholder="What tripped you up?">${esc(r.note || "")}</textarea></div>
  </aside></div></div>`;
}
let shown = "";
function draw(stay) {
  const h = location.hash.slice(1), l = byId[h.replace("lesson-", "")];
  const open = stay ? [...view.querySelectorAll("details")].map(d => d.open) : [], y = scrollY;
  view.innerHTML = l ? lesson(l) : h === "companies" ? companies() : h === "mocks" ? mocks() : course();
  if (stay) { view.querySelectorAll("details").forEach((d, i) => d.open = !!open[i]); scrollTo(0, y); }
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
  if (d.lang) { S.lang = d.lang; keep(); draw(true); focus(`[data-lang=${d.lang}]`); }
  else if ("co" in d) { S.co = d.co; keep(); draw(true); focus(`[data-co="${d.co}"]`); }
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
  r.done = [...s]; changed(here());
});
document.addEventListener("input", e => { if (e.target.id === "note") { rec(here()).note = e.target.value; changed(here()); } });
addEventListener("hashchange", () => draw());
draw(); tick(); connect().catch(() => {});
}
