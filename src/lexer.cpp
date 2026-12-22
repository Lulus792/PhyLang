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

std::optional<std::size_t> Lexer::findIndentationLevel(std::size_t indentationWidth) const {
    auto target = std::ranges::find(this->indentation, indentationWidth);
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
    const std::size_t indentationWidth = this->scanIndentation(begin);

    if (this->outOfRange()) {
        return Token{};
    }

    if (this->source.at(this->position) == '\r' || 
        this->source.at(this->position) == '\n') {
        return Token {};
    }

    if (this->indentation.back() < indentationWidth) {
        this->indentation.push_back(indentationWidth);
        return Token {
            .kind = TokenKind::Indent,
            .text = {},
            .begin = begin,
            .end = this->position,
        };
    } else if (this->indentation.back() > indentationWidth) {
        const auto level = findIndentationLevel(indentationWidth);
        if (!level) {
            return makeInvalidIndentation(begin);
        }
        this->pendingDedents = (this->indentation.size() - 1) - *level;

        return this->emitDedent();
    }
    return Token{};
}

void Lexer::skipSpacesAndTabs() {
    while (!this->outOfRange() &&
            (this->source.at(this->position) == ' ' ||
            this->source.at(this->position) == '\t')) {
        this->position++;
    }
}

std::size_t Lexer::scanIndentation(std::size_t &begin) {
    std::size_t indentationWidth = 0;
    const std::size_t previousWidth = this->indentation.back();
    while (!this->outOfRange()) {
        std::size_t width = {};
        const char c = this->source.at(this->position);
        switch (c) {
            case (' '):
                width = 1;
                break;
            case ('\t'):
                width = tabWidth;
                break;
            default:
                return indentationWidth;
        }
        if (indentationWidth <= previousWidth &&
            indentationWidth + width > previousWidth) {
            begin = this->position;
        }
        indentationWidth += width;
        this->position++;
    }
    return indentationWidth;
}

static TokenKind getTokenKind(char c) {
    switch (c) {
        case ('+'):
            return TokenKind::Plus;
        case ('\n'):
            return TokenKind::LineFeed;
        case ('\r'):
            return TokenKind::CarriageReturn;
        default:
            if (c >= '0' && c <= '9') {
                return TokenKind::IntegerLiteral;
            } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c ==  '_')) {
                return TokenKind::Identifier;
            } else {
                return TokenKind::InvalidCharacter;
            }
    }
}

void Lexer::consumeTokenText(Token &token) {
    if (token.kind == TokenKind::IntegerLiteral) {
        while (!this->outOfRange()) {
            const char c = this->source.at(this->position);
            if (token.kind != getTokenKind(c)) {
                return;
            }
            token.text += c;
            this->position++;
        }
    } else {
        while (!this->outOfRange()) {
            const char c = this->source.at(this->position);
            const TokenKind kind = getTokenKind(c);
            if (kind != TokenKind::IntegerLiteral  && kind != TokenKind::Identifier) {
                return;
            }
            token.text += c;
            this->position++;
        }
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
    skipSpacesAndTabs();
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
        case (TokenKind::Identifier):
            token.text += c;
            consumeTokenText(token);
            if (token.kind == TokenKind::Identifier && token.text == "return") {
                token.kind = TokenKind::Return;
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
