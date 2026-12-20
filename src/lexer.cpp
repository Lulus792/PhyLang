#include "lexer.hpp"
#include <algorithm>

Token Lexer::dedent(std::size_t begin, std::size_t spaces) {
    auto target = std::ranges::find(indentation, spaces);
        if (target == indentation.end()) {
            return Token {
                .kind = TokenKind::InvalidIndentation,
                .begin = begin,
                .end = this->position,
            };
        }
        this->indentation.pop_back();
        if (this->indentation.back() > spaces) {
            this->pendingDedents = (this->indentation.end() - 1) - target;
        }

    return Token {
        .kind = TokenKind::Dedent,
        .text = {},
        .begin = this->position,
        .end = this->position,
    };
}

Token Lexer::checkForIndentation() {
    if ((this->last != TokenKind::NewLine || this->outOfRange())) {
        return Token{};
    }

    std::size_t begin = this->position;
    this->skipSpaces();
    std::size_t spaces = this->position - begin;

    if (this->outOfRange()) {
        return Token{};
    }

    if (this->source.at(this->position) == '\r') {
        return Token {};
    } else if (this->source.at(this->position) == '\n') {
        return Token{}; 
    }

    if (this->indentation.back() < spaces) {
        begin += this->indentation.back();
        this->indentation.push_back(spaces);
        return Token {
            .kind = TokenKind::Indent,
            .text = {},
            .begin = begin,
            .end = this->position,
        };
    } else if (this->indentation.back() > spaces) {
        return this->dedent(begin, spaces);
    }
    return Token{};
}

void Lexer::skipSpaces() {
    while (!this->outOfRange() && this->source.at(this->position) == ' ') {
        this->position++;
    }
}

TokenKind getTokenKind(char c) {
    switch (c) {
        case ('+'):
            return TokenKind::Plus;
        case ('\n'):
            return TokenKind::LineFeed;
        case ('\t'):
            return TokenKind::Tabulator;
        case ('\r'):
            return TokenKind::CarriageReturn;
        default:
            if (c >= '0' && c <= '9') {
                return TokenKind::IntegerLiteral;
            } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                return TokenKind::Word;
            } else {
                return TokenKind::None;
            }
    }
}

void Lexer::consumeWhileSameKind(Token *token) {
    while (!this->outOfRange()) {
        char c = this->source.at(this->position);
        if (getTokenKind(c) != token->kind) {
            return;
        }
        token->text += c;
        this->position++;
    }
}

Token Lexer::next() {
    if (this->pendingDedents > 0) {
        this->pendingDedents--;
        this->indentation.pop_back();
        return Token {
            .kind = TokenKind::Dedent,
            .begin = this->position,
            .end = this->position,
        };
    }
    Token token = checkForIndentation();
    if (token.kind != TokenKind::None) {
        this->last = token.kind;
        return token;
    }
    skipSpaces();
    if (this->position >= this->size) {
        if (this->indentation.back() != 0) {
            return this->dedent(this->position, 0);
        }
        return Token{ 
            .kind = TokenKind::EndOfFile,
            .text = {},
            .begin = this->position,
            .end = this->position
        };
    }

    std::size_t begin = this->position;
    char c = this->source.at(this->position);
    this->position++;

    token = Token{
        .kind = getTokenKind(c),
        .text = {},
        .begin = begin,
        .end = this->position,
    };
   
    switch (token.kind) {
        case (TokenKind::LineFeed):
            token.kind = TokenKind::NewLine;
            this->last = token.kind;
            return token;
        case (TokenKind::CarriageReturn):
            if (!this->outOfRange()) {
                if (this->source.at(this->position) == '\n') {
                    this->position++;
                    token.kind = TokenKind::NewLine;
                    token.end = this->position;
                }
            }
            this->last = token.kind;
            return token;
        case (TokenKind::Tabulator):
        case (TokenKind::Plus):
            this->last = token.kind;
            return token;
        case (TokenKind::IntegerLiteral):
            token.text += c;
            consumeWhileSameKind(&token);
            token.end = this->position;
            break;
        case (TokenKind::Word):
            token.text += c;
            consumeWhileSameKind(&token);
            if (token.text == "exit") {
                token.kind = TokenKind::Exit;
            } else {
                token.kind = TokenKind::Word;
            }
            token.end = this->position;
            break;
        default:
            break;
    }
    this->last = token.kind;
    return token;
}
