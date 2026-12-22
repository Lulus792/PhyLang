#include "lexer.hpp"
#include <algorithm>

constexpr std::size_t tabWidth = 4;

Token Lexer::emitDedent() {
    this->indentation.pop_back();
    if (this->pendingDedents > 0) {
        this->pendingDedents--;
    }

    return Token {
        .kind = TokenKind::Dedent,
        .text = {},
        .begin = this->position,
        .end = this->position,
    };
}

Token Lexer::makeInvalidIndentation(std::size_t begin) {
    return Token {
        .kind = TokenKind::InvalidIndentation,
        .begin = begin,
        .end = this->position,
    };
}

std::optional<std::size_t> Lexer::findIndentationLevel(std::size_t spaces) {
    auto target = std::ranges::find(this->indentation, spaces);
    if (target == this->indentation.end()) {
        return std::nullopt; 
    }
    return target - this->indentation.begin();
}

Token Lexer::checkForIndentation() {
    if ((this->last != TokenKind::NewLine || this->outOfRange())) {
        return Token{};
    }

    std::size_t begin = this->position;
    std::size_t invalidbegin = begin;
    std::size_t spaces = this->scanIndentation(begin);

    if (this->outOfRange()) {
        return Token{};
    }

    if (this->source.at(this->position) == '\r' || 
        this->source.at(this->position) == '\n') {
        return Token {};
    }

    if (this->indentation.back() < spaces) {
        this->indentation.push_back(spaces);
        return Token {
            .kind = TokenKind::Indent,
            .text = {},
            .begin = begin,
            .end = this->position,
        };
    } else if (this->indentation.back() > spaces) {
        const auto level = findIndentationLevel(spaces);
        if (!level) {
            return makeInvalidIndentation(invalidbegin);
        }
        this->pendingDedents = (this->indentation.size() - 1) - *level;

        return this->emitDedent();
    }
    return Token{};
}

void Lexer::skipSpaces() {
    while (!this->outOfRange() && this->source.at(this->position) == ' ') {
        this->position++;
    }
}

std::size_t Lexer::scanIndentation(std::size_t &begin) {
    std::size_t spaces = 0;
    while (!this->outOfRange()) {
        if (this->source.at(this->position) == ' ') {
            spaces++;
        } else if (this->source.at(this->position) == '\t') {
            spaces += tabWidth; 
        } else {
            return spaces;
        }
        if (spaces <= this->indentation.back()) {
            begin++;
        }
        this->position++;
    }
    return spaces;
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
                return TokenKind::InvalidCharacter;
            }
    }
}

void Lexer::consumeWhileSameKind(Token &token) {
    while (!this->outOfRange()) {
        char c = this->source.at(this->position);
        if (getTokenKind(c) != token.kind) {
            return;
        }
        token.text += c;
        this->position++;
    }
}

Token Lexer::next() {
    if (this->pendingDedents > 0) {
        return this->emitDedent(); 
    }
    Token token = checkForIndentation();
    if (token.kind != TokenKind::None) {
        this->last = token.kind;
        return token;
    }
    skipSpaces();
    if (this->position >= this->size) {
        if (this->indentation.back() != 0) {
            return this->emitDedent();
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
            break;
        case (TokenKind::CarriageReturn):
            if (!this->outOfRange()) {
                if (this->source.at(this->position) == '\n') {
                    this->position++;
                    token.kind = TokenKind::NewLine;
                    token.end = this->position;
                }
            }
            break;
        case (TokenKind::IntegerLiteral):
            token.text += c;
            consumeWhileSameKind(token);
            token.end = this->position;
            break;
        case (TokenKind::Word):
            token.text += c;
            consumeWhileSameKind(token);
            if (token.text == "return") {
                token.kind = TokenKind::Return;
            } else {
                token.kind = TokenKind::Word;
            }
            token.end = this->position;
            break;
        case (TokenKind::InvalidCharacter):
            token.text += c;
            break;
        default:
            break;
    }
    this->last = token.kind;
    return token;
}
