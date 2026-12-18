# C Learnings

My learnings in the C programming language.

## Compile and Run a Program

### Manually with gcc or clang

```
gcc linked-list/linked_list.c -o linked-list/linked_list
./linked-list/linked_list
```

Useful flags: `-Wall -Wextra` (warnings), `-g` (debug info), `-lm` (link the math library).

### With `make`

Compiles into `build/bin/` and runs the program from the source file's directory.

```
make run FILE=linked-list/linked_list.c
make run FILE=file-handling/main.c ARGS="arg1 arg2"
make clean                  # remove build/
```

### With `run.sh`

Compiles to a temp directory and leaves no binary behind.

```
./run.sh linked-list/linked_list.c
```

### In VS Code

`Cmd+Shift+P` → `Tasks: Run Task` → `C: compile and run active file` (runs `make run` on the active file).

## Compilation Stages

```
source.c → [preprocess] → source.i → [compile] → source.s → [assemble] → source.o → [link] → executable
```

| Stage | What happens | Output |
|---|---|---|
| Preprocess | `#include` expanded, macros replaced, comments removed | `.i` |
| Compile | C translated to assembly | `.s` |
| Assemble | Assembly translated to machine code (relocatable object) | `.o` |
| Link | Object files and libraries combined, symbols resolved | executable |

### With `make`

```
make stages FILE=first-principles/pointers.c             # all stages; LINES=40 lines shown per stage
make stages FILE=first-principles/pointers.c LINES=100
```

Or one stage at a time:

```
make preprocess FILE=...   # .i
make asm FILE=...          # .s
make object FILE=...       # .o
make disasm FILE=...       # machine code bytes beside the instructions
make hex FILE=...          # raw bytes of the .o file
make exe FILE=...          # link; shows symbols and linked libraries
```

Full outputs are saved in `build/<name>/`. These targets use `-O0` and no `-g`, so the assembly stays close to the C code.

### Manually with gcc

```
gcc -E pointers.c -o pointers.i        # 1. preprocess
gcc -S -O0 pointers.i -o pointers.s    # 2. compile to assembly
gcc -c pointers.s -o pointers.o        # 3. assemble to machine code
gcc pointers.o -o pointers             # 4. link into an executable
```

Or directly from the C file:

```
gcc -E pointers.c -o pointers.i
gcc -S -O0 pointers.c -o pointers.s
gcc -c -O0 pointers.c -o pointers.o
gcc pointers.c -o pointers
```

Inspect each stage:

```
less pointers.i                        # preprocessed source (your code is at the end)
less pointers.s                        # assembly
objdump -d pointers.o                  # disassemble: address, machine code bytes, instruction
xxd pointers.o | head                  # raw bytes
nm pointers.o                          # symbols (U = undefined, resolved at link time)
file pointers.o pointers               # file types
otool -L pointers                      # linked libraries (macOS); use `ldd pointers` on Linux
```

For multiple source files, compile each to `.o` and link them together:

```
gcc -c main.c -o main.o
gcc -c util.c -o util.o
gcc main.o util.o -o app
```

## Problems with C

### C has too weak type safety

```
for (int i = 0; n; ++i) {
   printf("Hi C! \n");
}
```

C cannot even catch simple mistakes such as this where you used a non-boolean condition. It was supposed to say `i < n`. 

### Memory Allocation and Freeing

In C, It kind of manual allocation. Whenever you receive a pointer to some data, you never know if it is your problem to de-allocate it or not.

## Reference
1. [What is Wrong With C?](https://medium.com/codex/what-is-wrong-with-c-fca25affb127)
2. [Do We Need a Replacement for C?](https://erik-engheim.medium.com/do-we-need-a-replacement-for-c-3256a8b44814)
