# Third-party files

These are unmodified copies from npm, except where noted. They are here so the site works without calling another host.

| Folder | Package | Licence |
|---|---|---|
| `codemirror/` | codemirror 5.65.21 | MIT |
| `pyodide/` | pyodide 314.0.8 (CPython for the browser) | MPL-2.0, and the PSF licence for Python |
| `clang/` | @yowasp/clang 22.0.0-git20695-13 (LLVM, Clang, LLD, and the WASI C and C++ libraries) | ISC, and Apache-2.0 with LLVM exceptions |

In `pyodide/`, the standard library is stored as one JSON file of source text instead of a zip.

In `clang/`, the two large files are gzipped, and headers and libraries that the course doesn't use were left out of `llvm-resources.tar`.
