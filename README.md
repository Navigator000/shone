# shone

A minimalist, contributor-friendly Unix shell written entirely in C—built with zero-boilerplate Makefile generation (plsmake) so you don't have to wrestle with CMake just to compile a few C files.
(Built on Arch Linux. Not yet tested on Windows.)

# Why shone?

shone exists because of a long frustration with CMake and other compilation tools. When I first started out on C/C++, the biggest challenge I faced was learning how to actually work with Makefiles and CMakeLists.txt. This is fine for maybe a large project, but for smaller projects, it was a massive pain.

shone is built to be modular, minimalist and convenient for developers. It is meant to make your workflow easier, efficient and convenient.

# Quick Start

```bash
git clone https://github.com/Navigator000/shone.git
cd shone
make
./shone
```

# Features

## Built-in Commands

• **plsmake** [file1.c] ... [fileN.c] as <bin> with <flag> (or with <flag> as <bin>): Generates a clean Makefile with predefined compiler flags (safe, fast, fastdebug, release). Defaults to main with safe flags if omitted.
	 
   - Run plsmake flagch to inspect all predefined compiler flags.
	 
   - Pro tip: Chain it with make to compile immediately:

```bash
plsmake main.c funcs.c as shone with release && make
```
• **cd [dir]**: Changes the current working directory (defaults to $HOME).

• **sayhi**: Prints "hii".

• **exit**: Exits the shell cleanly.

## Shell Capabilities

• **Piping** (|): Pipe output between commands (e.g., cat main.c | grep include).

• **File Redirection** (<, >, >>): Input, overwrite, and append redirection—including attached forms (>out.txt) and combined pipelines.

• **Command Chaining** (&&, ;): Run commands conditionally with &&, or one after another with ;.

• **Signal Handling** (Ctrl+C): Cleanly interrupts running child processes without killing the shell prompt.

• **Arrow Navigation**: Command-line navigation support.

• **Tab Completion**: Completes command names (shone built-ins, common POSIX utilities, sudo and pacman). The rest of the name is previewed in gray before you press Tab. Arguments and file names are not completed.

All other commands are handled directly by the underlying Unix system.

# Checks

<div align="center">
	
[![shone CI](https://github.com/Navigator000/shone/actions/workflows/ci.yml/badge.svg)](https://github.com/Navigator000/shone/actions/workflows/ci.yml)

</div>


# Contributing

shone is intentionally kept modular and readable so anyone can jump in and add features. Check out the Issues tab for good first issues and help wanted tasks!

## Contributors

- @maxlongartist — File redirection (<, >, >>)
- @nafia1337 — SIGINT (Ctrl+C) signal handling
- @MonkeFaceMode — Multi-instance history, multi-line command execution
- @shrug26 — Tab-completion
- @Eljees — Command Redirection fix
