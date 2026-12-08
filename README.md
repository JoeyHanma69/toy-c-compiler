# Toy Compiler

Tiny C++17 compiler: `return <expr>;` with integers and `+ - *` to x86-64 assembly (Intel syntax).

Pipeline: `Lexer.h` -> `Parser.h` (AST in `AST.h`) -> `CodeGen.h`. Entry point is `main.cpp`.

## Build and run

```
g++ -std=c++17 -static main.cpp -o my_compiler.exe
.\my_compiler.exe > out.s
gcc out.s -o out.exe
.\out.exe
echo $LASTEXITCODE
```

The default program is `return 2 + 3 * 4 - 1;`, so the exit code is 13. Edit `sourceCode` in `main.cpp` to compile something else.
