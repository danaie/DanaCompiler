# DanaCompiler

DanaCompiler is a compiler for the Dana programming language. It translates a Dana source file into an intermediate representation (.imm), generates final assembly (.asm), and produces an executable binary. After building, the final compiler executable is placed in the compiler directory.

This project was developed as part of the ECE NTUA "Compilers" course.

## Authors

- Konstantakou Danai — GitHub: [@danaie](https://github.com/danaie)
- Gratsia Maria — GitHub: [@mariagratsia](https://github.com/mariagratsia)


## Requirements

- clang (with LLVM 18)
- llvm-config-18
- make
- flex and bison
- standard Unix utilities (rm, mv, etc.)

## Project structure
```
DanaCompiler/
├── ast/                ← semantic analysis and production of AST tree
├── compiler/           ← build directory and final compiler executable (run `make` here)
├── danaprograms/       ← test Dana programs
├── documentation/      ← Dana documentation
├── lexer/              ← lexical analysis
├── parser/             ← syntax analysis
└── README.md
```
## Building

Clone the repo, then:

```sh
cd compiler
make
```

- `make` (run in compiler/) builds the final compiler executable (default target).
- `make distclean` removes generated files and the compiler executable.
- `make debug` for debugging, prints logs during compiler construction.

To build the library:
```sh
clang -c stdlib_runtime.cpp -o stdlib.o
ar rcs libdana.a stdlib.o
```

## Usage

After building, run the compiler:

```sh
chmod +x danac
./danac [flags] source.dana
```

Flags:
- Default (no `-f` or `-i`): read source from the given file (any extension, e.g. `hello.dana`). Produces `samebasename.imm` (intermediate) and `samebasename.asm` (final) in the same directory as the source. Example: `/tmp/hello.dana` -> `/tmp/hello.imm` and `/tmp/hello.asm`.
- `-o file` : write the produced executable to `file`. If omitted, the executable is written to `./a.out` in the current working directory.
- `-O`       : optimization flag (optional).
- `-f`       : read source from stdin, output final code to stdout.
- `-i`       : read source from stdin, output intermediate code to stdout.

The compiler exits with status `0` on success and non‑zero on error.

## Testing

With provided runall script at /compiler:

```sh
chmod +x testing
./testing

```
