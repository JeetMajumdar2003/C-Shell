<div align="center">

# C-Shell

**A lightweight, POSIX-oriented shell implementation in C.**

[![Build Status](https://img.shields.io/badge/build-passing-2ea44f?style=for-the-badge&logo=github)](https://github.com/)
[![C Standard](https://img.shields.io/badge/std-C23-00599C?style=for-the-badge&logo=c&logoColor=white)](https://en.cppreference.com/w/c/23)
[![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=for-the-badge&logo=cmake&logoColor=white)](https://cmake.org/)
[![Platform](https://img.shields.io/badge/platform-linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)](https://kernel.org/)
[![License](https://img.shields.io/badge/license-MIT-000000?style=for-the-badge&logo=github)](./LICENSE)

[Features](#-features) •
[Getting Started](#-getting-started) •
[Usage](#-usage) •
[Development](#-development) •
[Documentation](#-documentation) •
[License](#-license)

</div>

<p align="center">
  <img src="assets/header.png" alt="C-Shell" width="1200" style="max-width:100%;height:auto;"/>
</p>

---

## 📖 About

**C-Shell** is a compact, educational shell implementation designed to demonstrate the core concepts of a POSIX shell. It bridges the gap between simple command runners and fully-featured shells like Bash or Zsh.

It is built with modern C standards (**C23**) and focuses on clean architecture, making it an excellent reference for understanding how shells work under the hood.

## ✨ Features

| Feature | Description |
| :--- | :--- |
| **Interactive REPL** | Robust command-line interface with prompt and input handling. |
| **Line Editing** | Arrow key navigation, history traversal, and basic editing. |
| **Builtins** | Essential commands: `cd`, `pwd`, `echo`, `exit`, `type`, `history`. |
| **Pipelines** | Connect commands via pipes: `cmd1 | cmd2 | cmd3`. |
| **Redirections** | Full support for `>`, `>>`, `2>`, `2>>` file descriptors. |
| **Tab Completion** | Context-aware autocompletion for commands and paths. |
| **Path Resolution** | Executes external binaries found in your `$PATH`. |

## 🚀 Getting Started

### Prerequisites

Ensure you have the following installed:

*   **C Compiler**: GCC or Clang (supporting C23 features)
*   **CMake**: Version 3.20 or higher
*   **Build System**: Ninja (recommended) or Make

### Installation

1.  **Clone the repository**
    ```bash
    git clone https://github.com/yourusername/c-shell.git
    cd c-shell
    ```

2.  **Configure and Build**
    We recommend an out-of-source build using Ninja:
    ```bash
    cmake -S . -B build -G Ninja
    cmake --build build
    ```

3.  **Run the Shell**
    ```bash
    ./build/c-shell
    ```

## 💻 Usage

Once inside **C-Shell**, you can use it just like your standard terminal.

### Built-in Commands

*   `cd <dir>` - Change the current working directory.
*   `pwd` - Print the current working directory.
*   `echo [args...]` - Display a line of text.
*   `type <name>` - Display information about command type.
*   `history` - View command history.
*   `exit` - Exit the shell.

### Examples

**File Redirection**
```bash
# Redirect output to a file
echo "Hello World" > hello.txt

# Append to a file
echo "Another line" >> hello.txt

# Redirect stderr
ls /non-existent 2> error.log
```

**Pipelines**
```bash
# Count files in current directory
ls | wc -l

# Search for a string in a file
cat README.md | grep "Shell"
```

## 🛠 Development

### Project Structure

```text
C-Shell/
├── src/            # Source code (*.c)
│   ├── builtins/
│   ├── completion/
│   ├── exec/
│   ├── history/
│   ├── line_edit/
│   ├── parser/
│   ├── path/
│   ├── redir/
│   ├── repl/
│   └── tokenizer/
├── include/        # Header files (*.h)
│   └── shell/
│       ├── builtins/
│       ├── completion/
│       ├── exec/
│       ├── history/
│       ├── line_edit/
│       ├── parser/
│       ├── path/
│       ├── redir/
│       ├── repl/
│       └── tokenizer/
├── tests/          # Unit and integration tests
├── docs/           # Documentation and design notes
├── scripts/        # Helper scripts for build/test
└── CMakeLists.txt  # Build configuration
```

**Note:** Headers are now organized under `include/shell/<component>/` and source files under `src/<component>/`. Top-level headers such as `compat.h` and `context.h` remain in `include/shell/`.

### Running Tests

The project uses CTest for testing.

```bash
ctest --test-dir build --output-on-failure
```

### Code Formatting

Keep the codebase clean using `clang-format`:

```bash
# Format all source files
git ls-files '*.c' '*.h' | xargs -r clang-format -style=file -i
```

### Helper Scripts

Check the `scripts/` directory for convenience wrappers:
*   `./scripts/build.sh` - Configure and build
*   `./scripts/run.sh` - Run the shell
*   `./scripts/test.sh` - Run the test suite
*   `./scripts/format.sh` - Format tracked C sources (`--check` to only detect changes)

For contribution workflow and PR guidance, see the [Contributing Guide](docs/CONTRIBUTING.md).

## 📚 Documentation

For deeper dives into the codebase:

*   [**Architecture Overview**](docs/ARCHITECTURE.md) - High-level design and component interaction.
*   [**Implementation Notes**](docs/BUILD_FROM_SCRATCH.md) - Step-by-step build guide and technical details.
*   [**Contributing Guide**](docs/CONTRIBUTING.md) - How to contribute, PR workflow, and formatting rules.
*   [**Roadmap**](docs/ROADMAP.md) - Planned features and priorities.

## 🙏 Acknowledgement

This project was inspired by the CodeCrafters "Build your own Shell" roadmap — many thanks to the [CodeCrafters](https://codecrafters.io) team for the clear, practical guidance and exercises: https://app.codecrafters.io/courses/shell/overview

## 📜 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

<div align="center">
  <sub>Built with ❤️ in C by <a href="https://github.com/JeetMajumdar2003">@JeetMajumdar2003</a></sub>
</div>

