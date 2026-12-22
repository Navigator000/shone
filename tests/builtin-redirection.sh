#!/bin/sh
set -eu

case "$1" in
    /*) bin=$1 ;;
    *) bin="$(pwd)/$1" ;;
esac
fixture=$(mktemp -d)
trap 'rm -fr -- "$fixture"' EXIT
cd "$fixture"
mkdir home subdir
export HOME="$fixture/home"
printf 'old contents\n' > builtin.txt

printf '%s\n' \
    'sayhi > builtin.txt' \
    'sayhi >> builtin.txt' \
    'cd subdir > cd.txt' \
    'echo restored > external.txt' \
    'sayhi < /dev/null > missing/output && echo should-not-run' \
    'echo stdout-restored' \
    'exit' | "$bin" > screen.txt 2> errors.txt

printf '\033[34mhii\n\033[0m\033[34mhii\n\033[0m' > expected.txt
cmp expected.txt builtin.txt
test ! -s cd.txt
grep -qx 'restored' subdir/external.txt
grep -qx 'stdout-restored' screen.txt
grep -q 'missing/output' errors.txt
if grep -Fq "$(printf '\033[34mhii')" screen.txt; then
    echo "redirected output leaked to stdout" >&2
    exit 1
fi
if grep -qx 'should-not-run' screen.txt; then
    echo "command after failed redirection ran" >&2
    exit 1
fi
