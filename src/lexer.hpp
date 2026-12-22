#pragma once

#include <string>
#include <vector>
#include <cstddef>
#include <optional>

enum class TokenKind {
    None,
    Return,
    IntegerLiteral,
    Plus,
    EndOfFile,
    Identifier,
    LineFeed,
    CarriageReturn,
    NewLine,
    Indent,
    Dedent,
    InvalidIndentation,
    InvalidCharacter,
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
    inline bool outOfRange() const {
        return this->position >= this->size;
    }
    Token emitDedent();
    Token checkForIndentation();
    void skipSpacesAndTabs();
    std::size_t scanIndentation(std::size_t &begin);
    void consumeTokenText(Token &token);
    std::optional<std::size_t> findIndentationLevel(std::size_t indentationWidth) const;
    Token makeInvalidIndentation(std::size_t begin);

public:
    Lexer(const std::string &source) : source(source), size(source.size()) {};
    Token next();
};
