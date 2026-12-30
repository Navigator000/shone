# Contributing to `shone`

Thanks for helping build `shone`! Before opening a pull request, please keep this in mind:

## Design Philosophy: Convenient Minimalism
* **Runs on a shitty potato:** Try to rely on as few third party dependencies as possible. Keep it minimalist! It should run on a potato!
* **Strict 10,000-line ceiling:** Keep files modular, readable, and under ~150 lines each where possible. Avoid heavy abstractions or bloat!
* **Fast & lightweight:** Stripped release binaries must stay under **100 KB** (enforced automatically by CI). If it's over 100kb, see where size can be stripped.

## Local Setup & Testing
```bash
git clone https://github.com
cd shone
make clean && make
```

Before submitting a PR, verify your changes compile cleanly with warnings enabled and pass AddressSanitizer:
```bash
gcc -Wall -Wextra -g -fsanitize=address,undefined -o shone_test *.c
```
You can also compile using the Makefile provided since it has much of the same flags.

## Pull Request Checklist
1. Keep changes focused on a single feature or bug fix.
2. Ensure all **shone CI** checks (`10k Line & 100KB Footprint Budget`, `Memory Safety`, and `Makefile Build & Smoke Tests`) pass.
3. Reference the issue number in your PR description (e.g., `Closes #5`).
