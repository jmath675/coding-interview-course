# Coding interview course

An eight-week course for coding interviews at Anthropic, Google and OpenAI: 19 lessons, each with a problem, hints, and a tested solution in Python, C++ and Rust.

| Folder | What it holds |
|---|---|
| `docs/` | The course site: lessons, company notes, mock loops, timer and review schedule |
| `exercises/` | One starter file per lesson and language, with tests already written |
| `solutions/` | The finished versions, with the same tests |

## Open the course

Open `docs/index.html` in a browser. There is nothing to install or build. Progress is saved in that browser only.

## Work on a lesson

Edit the files in `exercises/`, then run the tests. For lesson 3:

| Language | Command |
|---|---|
| Python 3.10+ | `cd exercises/python && python3 l03_binary_search_answer.py` |
| C++20 (GCC or Clang) | `cd exercises/cpp && make l03` |
| Rust 1.85+ | `cd exercises/rust && cargo test l03` |

A passing Python or C++ lesson prints `ok`. Lesson 19 is Python only: its file already contains code, and the code has bugs. Read it and write down what is wrong before you fix it.

Turn off Copilot and other completion tools while you practise. Most live rounds don't allow them.

## About the company notes

They were checked in December 2026 and link to their sources. Interview formats change, so trust your recruiter's instructions over anything here.
