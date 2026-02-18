#!/bin/sh

if [ "$1" != "" ]; then
    echo "Compiling $1"
    ./dana < $1 > a.ll || exit 1
    llc a.ll -o a.s
    clang a.s lib.a -o a.out
    if [ -e ./a.out ]; then
        ./a.out
        echo ""
    fi
fi