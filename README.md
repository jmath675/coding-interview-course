# Coding interview course

An eight-week course for coding interviews at Anthropic, Google and OpenAI: 19 lessons and 57 problems, with hints and tested solutions in Python, C++ and Rust. Each lesson has a warm-up, a core and a stretch problem, and an editor that runs your code against tests.

**Open it at https://jmath675.github.io/coding-interview-course/**

| Folder | What it holds |
|---|---|
| `docs/` | The course site: lessons, editor, company notes, mock loops, timer and review schedule |
| `exercises/` | One starter file per problem and language, with tests already written |
| `solutions/` | The finished versions, with the same tests |
| `tools/` | The sources that `exercises/`, `solutions/` and `docs/problems.js` are built from |

## Where the editor runs your code

| Language | Where |
|---|---|
| Python | In your browser, with Pyodide. The first run downloads about 13 MB. |
| C++20 | In your browser, with Clang compiled to WebAssembly. The first run downloads about 26 MB. Exceptions are turned off. |
| Rust | On the public [Rust Playground](https://play.rust-lang.org), so your code is sent there. |
| Lesson 17, core problem | It needs real threads, so Python and C++ go to [Compiler Explorer](https://godbolt.org). |

Your code and progress are saved in your browser only.

To run the site on your own computer, start `python3 -m http.server -d docs` and open http://localhost:8000. Opening `index.html` straight from the folder won't work, because browsers block the code runner there.

## Use your own editor

Edit the files in `exercises/`, then run the tests. File names start with the lesson number. Warm-up problems add an `a`, and stretch problems add a `b`. For lesson 3's core problem:

| Language | Command |
|---|---|
| Python 3.10+ | `cd exercises/python && python3 l03_*.py` |
| C++20 (GCC or Clang) | `cd exercises/cpp && make l03` |
| Rust 1.85+ | `cd exercises/rust && cargo test l03_` |

A passing Python or C++ file prints `ok`. Lesson 19 starts from code that has bugs. Read it and write down what is wrong before you fix it. Its core problem is Python only.

Turn off Copilot and other completion tools while you practise. Most live rounds don't allow them.

## Change or add a problem

Edit `tools/src` (core problems) or `tools/problems` (warm-up and stretch), then run `python3 tools/build.py .` to write the other folders again.

## About the company notes

They were checked in December 2026 and link to their sources. Interview formats change, so trust your recruiter's instructions over anything here.

Third-party files in `docs/vendor` keep their own licences, listed in [`docs/vendor/README.md`](docs/vendor/README.md).
