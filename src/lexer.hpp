#pragma once

#include <string>
#include <cstddef>

enum class TokenKind {
    None,
    Exit,
    IntegerLiteral,
    Plus,
    EndOfFile,
    Word,
    LineFeed,
    Tabulator,
    CarriageReturn,
    NewLine,
};

struct Token {
    TokenKind kind;
    std::string text;
    std::size_t begin;
    std::size_t end;
};

class Lexer {
private:
    std::size_t position = 0;
    std::string source;
    std::size_t size;

public:
    Lexer(const std::string &source) : source(source), size(source.size()) {};
    Token next();
};
