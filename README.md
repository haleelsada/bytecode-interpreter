# Bytecode Interpreter

This project implements a small end-to-end execution environment for a custom toy language. A source program is submitted through a mini shell, parsed into an abstract syntax tree (AST), compiled into bytecode, and executed on a custom virtual machine (VM). The same environment also exposes interactive debugging, heap inspection, manual garbage collection, and leak reporting.

The project combines the full lifecycle of a program:

1. Program submission and management from a shell.
2. Parsing into a structured AST.
3. Lowering the AST into bytecode instructions.
4. Executing bytecode on a stack-based VM.
5. Inspecting VM state and stepping through execution.
6. Tracking heap objects and reclaiming unreachable memory.

## Features

- Interactive mini shell with built-in program lifecycle commands.
- Custom language parser that builds an AST.
- Bytecode compiler for expressions, assignments, conditionals, and loops.
- Stack-based VM with variable slots and heap-allocated boxed integers.
- Interactive debugger with instruction stepping and breakpoints.
- Heap statistics, garbage collection, and leak reporting.
- Support for normal shell behavior such as `cd`, `exit`, external commands, pipes, redirection, and background jobs.

## Project Structure

```text
.
├── include/
│   ├── ast.h
│   ├── bytecode.h
│   ├── parser_driver.h
│   └── vm.h
├── src/
│   ├── ast.c
│   ├── bytecode.c
│   ├── lex.yy.c
│   ├── mini-debugger.c
│   ├── mini-shell.c
│   ├── parser.tab.c
│   ├── parser.tab.h
│   ├── parser_driver.c
│   └── vm.c
├── test/
│   ├── test1.lang
│   ├── test2.lang
│   ├── test3.lang
│   ├── test4.lang
│   ├── test5.lang
│   ├── test6.lang
│   └── test.sh
├── Makefile
├── Report.pdf
└── README.md
```

## Architecture

### 1. Mini Shell

The shell in `src/mini-shell.c` acts as the control plane for the project. It accepts source files, assigns an internal PID, stores per-program execution state, and exposes commands for running, debugging, memory inspection, garbage collection, and leak reporting.

Each submitted program is stored as a table entry containing:

- A shell-level PID.
- The source file name.
- The parsed AST.
- The compiled bytecode buffer.
- The initialized VM instance.

### 2. Parser and AST

The parser reads `.lang` files and constructs an AST representing declarations, assignments, expressions, `if` statements, and `while` loops.

The AST layer in `src/ast.c` also writes a textual tree dump to `program.ast` when a program is submitted. That makes it easier to inspect how the parser understood the source program.

### 3. Bytecode Compiler

The compiler in `src/bytecode.c` walks the AST and emits bytecode instructions such as:

- `BC_PUSH_INT`
- `BC_LOAD`
- `BC_STORE`
- `BC_ADD`, `BC_SUB`, `BC_MUL`, `BC_DIV`
- `BC_EQ`, `BC_NEQ`, `BC_LT`, `BC_GT`, `BC_LE`, `BC_GE`
- `BC_JMP`
- `BC_JMP_IF_FALSE`
- `BC_HALT`

Variables are assigned simple numeric slots in a symbol table and stored in the VM's `vars[]` array.

### 4. Virtual Machine

The VM in `src/vm.c` is a stack-based interpreter. Every integer value is heap-allocated as a `HeapObj`, then references to those objects are pushed on the operand stack or stored in variable slots.

The VM maintains:

- A program counter `pc`.
- A stack pointer `sp`.
- An operand stack of object references.
- A variable-slot array.
- A linked-list heap of allocated objects.

### 5. Debugging and Memory Tracking

The debugger in `src/mini-debugger.c` attaches directly to the VM and supports:

- Register and state dumping.
- Single-instruction stepping.
- Continue-until-breakpoint execution.
- Adding and removing breakpoints by instruction index.

The VM also supports:

- Heap usage reporting with `memstat`.
- Mark-and-sweep style collection with `gc`.
- Leak reporting with `leaks`.

## Custom Language

The language is intentionally small and expression-oriented. Supported constructs include:

- Variable declarations with optional initialization.
- Variable assignment.
- Integer literals.
- Arithmetic operators: `+`, `-`, `*`, `/`
- Comparison operators: `==`, `!=`, `<`, `>`, `<=`, `>=`
- `if` / `else`
- `while`
- Blocks using braces.

### Syntax Examples

Variable declaration and assignment:

```lang
var x = 10;
var y = 2;
var z;
z = x * y + 5;
```

Conditional:

```lang
var x = 10;
var y = 3;

if (x > y) {
    x = x - y;
} else {
    x = y;
}
```

Loop:

```lang
var i = 0;
var total = 0;

while (i < 5) {
    total = total + i;
    i = i + 1;
}
```

## Build

### Prerequisites

- `gcc`
- `make`

The parser and lexer sources are already generated in `src/`, so you do not need Bison or Flex to build the current tree.

### Compile

```bash
make
```

This builds:

- `mini-shell`
- `test1`
- `test2`

### Clean

```bash
make clean
```

## How To Run

Start the shell:

```bash
./mini-shell
```

Inside the shell, submit a program:

```text
submit test/test1.lang
```

The shell will parse the program, compile it to bytecode, assign a PID, and write the AST dump to `program.ast`.

Run the submitted program:

```text
run 1
```

This executes the VM to completion and prints a VM state dump showing the final program counter, stack state, variable slots, and total heap objects allocated.

## Shell Commands

### Program Management

- `submit <file.lang>`: Parse and compile a source program, then register it under a shell PID.
- `run <pid>`: Execute the compiled bytecode to completion.
- `debug <pid>`: Attach the interactive VM debugger.
- `kill <pid>`: Stop execution for a tracked program. This is mostly relevant to the shell's process-control path.

### Memory Commands

- `memstat <pid>`: Show total heap objects and approximate heap usage.
- `gc <pid>`: Run garbage collection and print the number of freed objects.
- `leaks <pid>`: Report currently retained heap objects.

### General Shell Behavior

The shell also supports:

- `cd`
- `exit`
- External commands through `execvp`
- Input/output redirection
- Single pipelines
- Background execution using `&`
- Simple command history using arrow keys

## Debugger Commands

After running `debug <pid>`, the debugger prompt is:

```text
(vm-dbg)
```

Supported commands:

- `regs`: Dump VM state.
- `s`: Step one instruction.
- `c`: Continue until a breakpoint or program termination.
- `bp <pc>`: Set a breakpoint at an instruction index.
- `rbp <pc>`: Remove a breakpoint.
- `quit`: Leave the debugger.

### Debugger Example

```text
submit test/test2.lang
debug 1
(vm-dbg) regs
(vm-dbg) bp 4
(vm-dbg) c
(vm-dbg) s
(vm-dbg) quit
```

## Example Session

```text
./mini-shell
submit test/test1.lang
run 1
memstat 1
gc 1
leaks 1
exit
```

Observed behavior on the current implementation:

- `run` executes the program and prints a VM dump.
- `memstat` counts total heap objects and shows approximate bytes used.
- `gc` frees objects that are no longer referenced by the VM stack or variable slots.
- `leaks` reports objects still retained after collection.

## Notes About the Current Implementation

- Values are boxed as heap objects even for plain integers. This makes heap tracking easy to observe during execution.
- The VM keeps variable-slot references alive, so `gc` will not free objects still stored in variables.
- `program.ast` is generated during submission and overwritten/appended by the AST printer.
- The provided `test/test.sh` exercises shell-like behavior, but some paths in that script refer to files that are not present in this repository. The `.lang` files under `test/` are the reliable language examples for this interpreter pipeline.

## Suggested Demo Flow

For a quick walkthrough during evaluation or interviews:

1. Run `make`.
2. Start `./mini-shell`.
3. Submit `test/test1.lang`.
4. Run the program with `run 1`.
5. Inspect memory with `memstat 1`.
6. Run `gc 1`.
7. Check retained objects with `leaks 1`.
8. Submit another program and enter `debug <pid>` to show stepping and breakpoints.

## Repository Summary

This project demonstrates how a language toolchain can be assembled into one working system:

- Frontend: parsing into AST.
- Middle-end: lowering into bytecode.
- Backend/runtime: stack VM execution.
- Tooling: debugger and heap introspection.

It is a compact systems project that shows compiler, VM, shell, and runtime concepts working together in one codebase.
