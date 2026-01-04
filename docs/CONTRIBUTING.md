# Contributing to C-Shell

Thanks for your interest in contributing! This guide explains how to contribute, run the project, and keep changes consistent with the project's style and processes.

---

## 🧭 Quick start

- Fork the repository and create a feature branch from `main`:

  ```bash
  git checkout -b feat/your-feature
  ```

- Build locally (recommended out-of-source build):

  ```bash
  cmake -S . -B build -G Ninja
  cmake --build build
  ```

- Run tests:

  ```bash
  ./build/shell_tests
  ```

- Format changes before committing:

  ```bash
  ./scripts/format.sh
  ```

---

## ✨ What to contribute

- Bug fixes and test coverage
- Small, well-scoped features
- Documentation and examples
- Refactors that improve readability or modularity

If your change touches file layout or moves files, please:
- Update the relevant docs (`docs/ARCHITECTURE.md`, `docs/BUILD_FROM_SCRATCH.md`) with new paths and links
- Run the formatter and build/tests locally
- Keep changes split into logical commits (move/rename in one commit, code changes in another)

---

## 🛠 Branching & PR workflow

- Branch naming: use `feat/...`, `fix/...`, `chore/...`, or `docs/...`
- Keep PRs focused and small when possible
- Add tests for bug fixes and new functionality
- Ensure CI passes (formatting, build, tests) before requesting review
- Use a descriptive PR title and a short summary of the change

---

## 🔧 Tests & CI

- Unit tests are in `tests/` and are run by the test executable `build/shell_tests`.
- Add unit tests for new behavior or to prevent regressions.
- CI will run the build, formatting checks, and tests on PRs.

---

## 🎨 Code style

- Project uses `clang-format` with the repo style file. Run:

  ```bash
  git ls-files '*.c' '*.h' | xargs -r clang-format -style=file -i
  ```

- Run `./scripts/format.sh` to format tracked C files.
- Keep functions and files small, prefer clear interfaces and readable code.

---

## 📝 Commit messages

Use short, clear commit messages. A conventional format is helpful, for example:

```
feat: add tab completion for executables
fix: avoid double-free in history
docs: update architecture docs for modular layout
```

---

## 📣 Reporting issues

Open an issue with:
- A short title
- Steps to reproduce (or a minimal test case)
- Expected behaviour and actual behaviour
- Any relevant logs or outputs

---

## 🤝 Code of Conduct

Be respectful and constructive. If you encounter problems with contributors, open an issue or contact a project maintainer.

---

## 👥 Maintainers / Contact

- PRs and issues will be reviewed by the core maintainers. If you need help, open an issue describing your plan and we can advise.

---

## 🔖 Credits

This project and its learning guide are inspired by the CodeCrafters "Build your own Shell" course. Thanks to CodeCrafters for the exercises and guidance.
