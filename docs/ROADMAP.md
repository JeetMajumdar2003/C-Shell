# Roadmap

This document summarizes the **current implemented features** and the planned/desired features for C-Shell. It also lists short-term priorities and suggested milestones for contributors.

---

## Implemented features (current)

- [x] REPL and prompt — [`src/repl/repl.c`](../src/repl/repl.c)
- [x] Line editing (raw mode), arrow navigation — [`src/line_edit/line_edit.c`](../src/line_edit/line_edit.c)
- [x] Tokenizer with quoting/backslash rules — [`src/tokenizer/tokenizer.c`](../src/tokenizer/tokenizer.c)
- [x] Parser and pipeline builder — [`src/parser/parser.c`](../src/parser/parser.c)
- [x] Execution (fork/execv/waitpid) and pipeline wiring — [`src/exec/exec.c`](../src/exec/exec.c)
- [x] Redirection extraction and application (`>`, `>>`, `2>`, `2>>`) — [`src/redir/redir.c`](../src/redir/redir.c)
- [x] Builtins: `echo`, `pwd`, `cd`, `type`, `history`, `exit` — [`src/builtins/builtins.c`](../src/builtins/builtins.c)
- [x] PATH resolution and executable lookup — [`src/path/path.c`](../src/path/path.c)
- [x] Basic tab completion for builtins/executables — [`src/completion/completion.c`](../src/completion/completion.c)
- [x] Command history storage and persistence helpers — [`src/history/history.c`](../src/history/history.c)
- [x] Unit tests and small test harness — `tests/` and `./build/shell_tests`
- [x] Project docs: `docs/ARCHITECTURE.md`, `docs/BUILD_FROM_SCRATCH.md`

---

## 🚧 Near-term / High priority

- [ ] Improve builtin `exit` semantics (support `exit <status>` like bash)
  - Why: More compatible UX and easier testing.
  - Files: [`src/builtins/builtins.c`](../src/builtins/builtins.c)
- [ ] Add more completion scenarios (arguments, file paths, partial lists)
  - Files: [`src/completion/completion.c`](../src/completion/completion.c)
- [ ] Increase test coverage (redirection edge cases, tokenizer edge cases, pipeline behavior)
  - Add unit tests under `tests/` and CI job(s).
- [ ] Add a `CONTRIBUTING.md` / PR template (done) and test instructions in docs

---

## 🧭 Medium-term / Planned features

- [ ] Background jobs and job control (e.g., `&`, `fg`, `bg`)
- [ ] Command substitution / simple scripting features
- [ ] Brace/tilde/variable expansion improvements
- [ ] More builtins (e.g., `export`, `unset`, `alias`)
- [ ] Better error handling and consistent exit codes
- [ ] Config file support for defaults (e.g., `~/.cshellrc`)

---

## 🔭 Long-term / Stretch ideas

- [ ] Plugin or extension API for custom commands
- [ ] Improved completion UI (multi-column, fuzzy completion)
- [ ] Portability: Windows / BSD support and CI matrix
- [ ] Performance optimizations (reduce fork/alloc overhead for simple builtins)
- [ ] Packaging and distribution (deb/rpm/homebrew)

---

## 🧩 How to contribute

- Pick an item and open an issue describing the planned approach.
- Keep PRs small and focused; update `docs/` if file layout changes.
- Add unit tests for bug fixes and new behavior.

---

## 📅 Suggested milestones (example)

- [ ] Stabilize core parsing/tokenizer (tests + fixes)
- [ ] Expand test coverage for redirection and pipelines
- [ ] Add `exit <status>` and update REPL behavior/tests
- [ ] Expand completion engine to support argument/path completion
- [ ] Implement basic job control

---

If you want, I can open issues for the high-priority items listed above and assign suggested labels/estimates.
