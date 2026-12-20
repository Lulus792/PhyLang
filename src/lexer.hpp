#pragma once

#include <string>
#include <vector>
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
    Indent,
    Dedent,
    InvalidIndentation,
};

struct Token {
    TokenKind kind = TokenKind::None;
    std::string text = {};
    std::size_t begin = {};
    std::size_t end = {};
};

class Lexer {
private:
    std::size_t position = 0;
    std::string source;
    std::size_t size;
    std::vector<std::size_t> indentation = { 0 };
    TokenKind last = TokenKind::NewLine;
    std::size_t pendingDedents = 0;

private:
    inline bool outOfRange() {
        return this->position >= this->size;
    }
    Token dedent(std::size_t begin, std::size_t spaces);
    Token checkForIndentation();
    void skipSpaces();
    void consumeWhileSameKind(Token *token);

public:
    Lexer(const std::string &source) : source(source), size(source.size()) {};
    Token next();
};
