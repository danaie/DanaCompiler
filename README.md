# DanaCompiler

DanaCompiler is a compiler for the Dana programming language. It translates a Dana source file into an intermediate representation (.imm), generates final assembly (.asm), and produces an executable binary. After building, the final compiler executable is placed in the compiler directory.

This project was developed as part of the ECE NTUA "Compilers" course.

## Authors

- Konstantakou Danai — GitHub: [@danaie](https://github.com/danaie)
- Gratsia Maria — GitHub: [@mariagratsia](https://github.com/mariagratsia)

## Requirements

To build and run the Dana compiler, you will need the following dependencies installed on your system:

- **clang** (built with LLVM 18)
- **llvm-config-18**
- **make** (GNU Make for building the project)
- **flex and bison** (for lexical and syntax analysis)
- Standard Unix utilities (`rm`, `mv`, `chmod`, etc.)

## Project Structure

```text
DanaCompiler/
├── ast/                    ← Semantic analysis, type checking, and AST generation
├── compiler/               ← Build directory, testing scripts, and final compiler executable
├── danaprograms/           ← Collection of Dana test programs
│   ├── benchmark/          ← Computationally heavy programs for testing optimization/speed
│   ├── dana-programs/      ← Valid Dana programs to verify correct compilation
│   └── programs-erroneous/ ← Intentionally invalid programs to test compiler error handling
├── documentation/          ← Language specifications and Dana documentation
├── lexer/                  ← Lexical analysis rules (Flex)
├── parser/                 ← Syntax analysis rules (Bison)
└── README.md
```

## Building

First, clone the repository to your local machine. Then, navigate to the compiler directory to build the project:

```sh
cd compiler
make
```

- `make` (run in compiler/) builds the final compiler executable (default target).
- `make distclean` removes generated files and the compiler executable.
- `make debug` for debugging, prints logs during compiler construction.

### Building the Runtime Library

To compile Dana programs successfully, you must also build the standard runtime library:

```sh
cd compiler
clang -c stdlib_runtime.cpp -o stdlib.o
ar rcs libdana.a stdlib.o
```

## Usage

After building, run the compiler:

```sh
cd compiler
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

### Functional Testing

To verify that the compiler correctly handles standard, valid code, we run the testing script. This script automatically compiles and executes all the Dana programs located inside the danaprograms/dana-programs/ directory with their given input, and also compares the result to the correct. 

```sh
cd compiler
chmod +x testing
./testing

```
### Error Handling Testing

To ensure the compiler catches invalid syntax and semantic errors properly, we run the testing-err script. This executes the intentionally broken programs in the danaprograms/programs-erroneous/ directory and verifies that the compiler fails gracefully with a non-zero exit code.

```sh
compiler
chmod +x testing-err
./testing-err
```

### Benchmark and Optimization Testing

To evaluate the compiler's performance when using the optimization flags -O1 and -O2, we provide the benchmark script. This script runs the computationally intensive programs located in the danaprograms/benchmark/ directory and logs the compilation and execution times. Each benchmark target a specific llvm optimization.

```sh
cd compiler
chmod +x test_opt_time
./test_opt_time
```