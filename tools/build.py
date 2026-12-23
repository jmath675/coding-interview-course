"""Build everything from the sources: the practice kit, and docs/problems.js for the site.

src/        hand-written core problems, one file per language, with @solution and @stub markers
problems/   warm-up and stretch problems in a small text format, with shared test cases
"""
import json, pathlib, re, shutil, sys
HERE = pathlib.Path(__file__).parent
OUT = pathlib.Path(sys.argv[1])
NAMES = {'01':'prefix_sums','02':'sliding_window','03':'binary_search_answer','04':'intervals','05':'k_way_merge','06':'lru_cache','07':'tree_diameter','08':'trie_word_search','09':'grid_bfs','10':'topological_order','11':'union_find','12':'dijkstra_states','13':'dp_job_scheduling','14':'dp_edit_distance','15':'versioned_store','16':'resumable_iterator','17':'concurrent_crawler','18':'stack_samples','19':'rate_limiter_review'}
LANGS = {'py': ('python', '#'), 'cpp': ('cpp', '//'), 'rs': ('rust/src', '//')}
T = {'int': ('int', 'long long', 'i64', 'i64'), 'bool': ('bool', 'bool', 'bool', 'bool'), 'str': ('str', 'string', '&str', 'String'),
     'int[]': ('list[int]', 'vector<long long>', '&[i64]', 'Vec<i64>'), 'str[]': ('list[str]', 'vector<string>', '&[String]', 'Vec<String>'),
     'int[][]': ('list[list[int]]', 'vector<vector<long long>>', '&[Vec<i64>]', 'Vec<Vec<i64>>')}
camel = lambda s: re.sub(r'_(\w)', lambda m: m[1].upper(), s)
q = lambda s: json.dumps(s)

def lit(v, t, lang, owned=False):
    if t == 'bool': return repr(v) if lang == 'py' else str(v).lower()
    if t == 'int': return str(v) + ('LL' if lang == 'cpp' and abs(v) > 2**31 - 1 else '')
    if t == 'str': return q(v) + ('.to_string()' if lang == 'rs' and owned else '')
    parts = [lit(x, t[:-2], lang, True) for x in v]
    if lang == 'py': return '[' + ', '.join(parts) + ']'
    if lang == 'cpp': return T[t][1] + '{' + ', '.join(re.sub(r'^vector<.*?>(?={)', '', p) if t == 'int[][]' else p for p in parts) + '}'
    if owned: return 'vec![' + ', '.join(parts) + ']'
    return f'&[{", ".join(parts)}]' if v else '&[]'

def signature(p, lang):
    ps = p['params']
    if lang == 'py': return f"def {p['fn']}({', '.join(f'{n}: {T[t][0]}' for n, t in ps)}) -> {T[p['ret']][0]}:"
    if lang == 'cpp': return f"{T[p['ret']][1]} {camel(p['fn'])}({', '.join((T[t][1] if t in ('int', 'bool') else f'const {T[t][1]}&') + ' ' + n for n, t in ps)})"
    return f"pub fn {p['fn']}({', '.join(f'{n}: {T[t][2]}' for n, t in ps)}) -> {T[p['ret']][3]}"

def stub(p, lang):
    if lang + 'bug' in p['code']: return p['code'][lang + 'bug']
    s = signature(p, lang)
    return {'py': f'{s}\n    raise NotImplementedError\n', 'cpp': f'{s} {{\n    throw logic_error("todo");\n}}\n', 'rs': f'{s} {{\n    todo!()\n}}\n'}[lang]

def tests(p, lang):
    """One assertion per case, in the language's own test style."""
    lines = []
    for args, want in p['cases']:
        call = f"{camel(p['fn']) if lang == 'cpp' else p['fn']}({', '.join(lit(v, t, lang) for v, (_, t) in zip(args, p['params']))})"
        w = lit(want, p['ret'], lang, True)
        if lang == 'rs' and want == []: w = f"Vec::<{T[p['ret']][3][4:-1]}>::new()"
        lines.append({'py': f'    assert {call} == {w}', 'cpp': f'    CHECK(({call} == {w}));', 'rs': f'    assert_eq!({call}, {w});'}[lang])
    body = '\n'.join(lines)
    return {'py': f'def tests():\n{body}\n', 'cpp': f'int main() {{\n{body}\n    puts("ok");\n}}\n',
            'rs': f"#[test]\nfn l{p['id']}() {{\n{body}\n}}\n"}[lang]

def page_tests(p, lang):
    """The same cases for the site's editor, which shows what each call returned."""
    if lang == 'py': return tests(p, lang)
    lines = []
    for args, want in p['cases']:
        call = f"{camel(p['fn']) if lang == 'cpp' else p['fn']}({', '.join(lit(v, t, lang) for v, (_, t) in zip(args, p['params']))})"
        shown = f"{p['fn']}({', '.join(json.dumps(v) for v in args)})"
        w = lit(want, p['ret'], lang, True)
        lines.append(f"    check({q(shown)}, [] {{ return {call}; }}, {w + 'LL' if p['ret'] == 'int' and not w.endswith('L') else w});" if lang == 'cpp' else f"    check({q(shown)}, || {call}, {w});")
    return ('int main() {\n' if lang == 'cpp' else 'fn main() {\n') + '\n'.join(lines) + '\n}\n'

def parse(text):
    for chunk in re.split(r'^=== ', text, flags=re.M)[1:]:
        head, body = chunk.split('\n', 1)
        id_, level, title, sig = [x.strip() for x in head.split(' | ')]
        m = re.match(r'(\w+)\((.*)\) -> (.+)$', sig)
        parts = re.split(r'^--- (\w+)\n', body, flags=re.M)
        p = dict(id=id_, level=level, title=title, fn=m[1], ret=m[3], params=[tuple(x.strip().split(': ')) for x in m[2].split(', ')],
                 hints=[], cases=[], code=dict(zip(parts[1::2], parts[2::2])))
        prose = []
        for line in parts[0].strip().split('\n'):
            if line.startswith('? '): p['hints'].append(line[2:])
            elif line.startswith('! '): p['cx'] = line[2:]
            elif line.startswith('> '):
                a, w = line[2:].rsplit(' => ', 1); p['cases'].append((json.loads(f'[{a}]'), json.loads(w)))
            else: prose.append(line)
        p['text'] = ' '.join(prose)
        yield p

# the in-browser compiler has no exceptions, so the site's C++ starters call todo() instead
page_stub = lambda t, lang: t.strip().replace('throw logic_error("todo");', 'todo();') + '\n'

CORE = re.compile(r'(?:#|//)@solution\n(.*?)(?:#|//)@stub\n(.*?)(?:#|//)@end\n', re.S)
CPP_HEAD = '#include <bits/stdc++.h>\n#include "check.h"\nusing namespace std;\n'
PY_MAIN = '\n\nif __name__ == "__main__":\n    tests()\n    print("ok")\n'
page = {}      # problem id -> data for the site
files = []     # (language, file stem, before, stub, solution, after)
for num, name in NAMES.items():
    entry = page[num + 'm'] = {'stub': {}, 'code': {}, 'test': {}}
    for lang in LANGS:
        f = HERE / 'src' / lang / f'{num}.{lang}'
        if not f.exists(): continue
        t = f.read_text(); m = CORE.search(t)
        before, after = t[:m.start()], t[m.end():]
        files.append((lang, f'l{num}_{name}', before, m[2], m[1], after))
        given = before.replace(CPP_HEAD, '').strip()
        given = given + '\n\n' if given else ''
        entry['stub'][lang], entry['code'][lang] = given + page_stub(m[2], lang), given + m[1].strip() + '\n'
        entry['test'][lang] = after.strip()
for f in sorted((HERE / 'problems').glob('*.txt')):
    for p in parse(f.read_text()):
        entry = page[p['id']] = {k: p[k] for k in ('level', 'title', 'text', 'hints', 'cx')} | {'stub': {}, 'code': {}, 'test': {}}
        entry['ex'] = [f"{', '.join(json.dumps(v) for v in a)}  →  {json.dumps(w)}" for a, w in p['cases'][:2]]
        for lang in LANGS:
            before, after = (CPP_HEAD + '\n' if lang == 'cpp' else ''), '\n' + tests(p, lang)
            files.append((lang, f"l{p['id']}_{p['fn']}", before, stub(p, lang), p['code'][lang], after))
            entry['stub'][lang], entry['code'][lang], entry['test'][lang] = page_stub(stub(p, lang), lang), p['code'][lang], page_tests(p, lang).strip()

for which in ('exercises', 'solutions'):
    shutil.rmtree(OUT / which, ignore_errors=True)
    for lang, (folder, _) in LANGS.items():
        d = OUT / which / folder; d.mkdir(parents=True)
        for l, stem, before, st, sol, after in files:
            if l == lang:
                body = before + (sol if which == 'solutions' else st) + after
                (d / f'{stem}.{lang}').write_text(body.rstrip() + PY_MAIN if lang == 'py' else body)
    d = OUT / which
    shutil.copy(HERE / 'src/cpp/check.h', d / 'cpp')
    shutil.copy(HERE / 'src/cpp/Makefile', d / 'cpp')
    mods = sorted(s for l, s, *_ in files if l == 'rs')
    (d / 'rust/src/lib.rs').write_text(('#![allow(unused_variables, dead_code)]\n\n' if which == 'exercises' else '') + ''.join(f'pub mod {m};\n' for m in mods))
    (d / 'rust/Cargo.toml').write_text('[package]\nname = "interview-kit"\nversion = "0.1.0"\nedition = "2024"\n')
(OUT / 'docs').mkdir(exist_ok=True)
(OUT / 'docs/problems.js').write_text('// Generated by tools/build.py from tools/src and tools/problems.\n// id: lesson number + a (warm-up), m (core) or b (stretch).\nconst PROBLEMS = ' + json.dumps(page, indent=1, ensure_ascii=False) + ';\n')
print(len(page), 'problems,', len(files), 'files')
