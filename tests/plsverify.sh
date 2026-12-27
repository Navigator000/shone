#!/bin/sh

if [ -z "$1" ]; then
    echo "Usage: ./scripts/ship.sh \"commit message\""
    exit 1
fi

find src include -name '*.c' -o -name '*.h' | xargs clang-format -i
make clean && make || exit 1
git status -s
git add .
git commit -m "$1"
