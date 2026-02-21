#!/bin/sh

if [ "$1" != "" ]; then
    echo "Compiling $1"
    ./dana < $1 > a.ll || exit 1
    llc a.ll -o a.s || exit 1
    clang -no-pie a.s libdana.a -o a.out || exit 1
    if [ -e ./a.out ]; then
        ./a.out
        echo ""
    fi
fi