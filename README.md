# PhyLang

PhyLang is a compiled language in development. Its compiler is written in c++20 and will initially
target x86-64 assembly on Linux.

## Language design

PhyLang uses Python-style indentation to define blocks for functions, loops, and conditionals.
An increase in indentation starts a block; a decrease ends one or more blocks and must
return to a previous indentation level. At the start of a line, each tab counts as four spaces for indentation.
Blank lines do not change the block structure. Examples use four spaces per level as a style convention.
Identifiers start with an ASCII letter or underscore and may contain digits after the first character.

This is a sketch of the proposed syntax, not a program the compiler can run yet:

```text
int count_down(int n):
    while (n > 0):
        n = n - 1
    return n

if (count_down(3) == 3):
    return 0
return 1
```

In this sketch, `return n` is still inside the function but outside the loop. `return 1` is outside the `if` block.

## Current status
The lexer emits one token at a time and records each token's byte range in the source.
It recognizes integer literal, identifiers, the `return` keyword, `+`, and both LF and CRLF
line endings. There is no parser or assembly output yet.

## Run the lexer tests

From the repository root, with a c++20-capable `g++`:

```sh
g++ -std=c++20 -Wall -Wextra -I src src/lexer.cpp tests/lexer_tests.cpp -o lexer-tests
./lexer-tests
```

## Roadmap

- [x] Tokenize basic input and track source positions.
- [x] Track indentation levels and emit `Indent` and `Dedent` tokens.
- [ ] Parse expressions, statements, and nested blocks.
- [ ] Generate x86-64 assembly for a minimal program.
