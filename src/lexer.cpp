#include "lexer.hpp"

Token Lexer::checkForIndentation() {
    if (this->last.kind == TokenKind::NewLine && !this->outOfRange()) {
        std::size_t spaces = 0;
        std::size_t begin = this->position;
        while (!this->outOfRange() && this->source.at(this->position) == ' ') {
            spaces++;
            this->position++;
        }
        if (!this->outOfRange()) {
            if (this->source.at(this->position) == '\r') {
                begin = this->position;
                this->position++;
                if (!this->outOfRange()) {
                    if (this->source.at(this->position) == '\n') {
                        this->position++;
                        return Token {
                            .kind = TokenKind::NewLine,
                            .text = {},
                            .begin = begin,
                            .end = this->position,
                        };
                    }
                }
            } else if (this->source.at(this->position) == '\n') {
                begin = this->position;
                this->position++;
                return Token {
                    .kind = TokenKind::NewLine,
                    .text = {},
                    .begin = begin,
                    .end = this->position,
                };
            } else if (this->indentation.back() < spaces) {
                begin += this->indentation.back();
                this->indentation.push_back(spaces);
                return Token {
                    .kind = TokenKind::Indent,
                    .text = {},
                    .begin = begin,
                    .end = this->position,
                };
            } else if (this->indentation.back() > spaces) {
                this->indentation.pop_back();
                return Token {
                    .kind = TokenKind::Dedent,
                    .text = {},
                    .begin = begin + this->indentation.back(),
                    .end = this->position,
                };
            }
        }
    }
    return Token {
        .kind = TokenKind::None,
        .text = {},
        .begin = {},
        .end = {},
    };
}

void Lexer::jumpToNextLiteral() {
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
    Token token = checkForIndentation();
    if (token.kind != TokenKind::None) {
        this->last = token;
        return token;
    }
    jumpToNextLiteral();
    if (this->position >= this->size) {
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
            this->last = token;
            return token;
        case (TokenKind::CarriageReturn):
            if (!this->outOfRange()) {
                if (this->source.at(this->position) == '\n') {
                    this->position++;
                    token.kind = TokenKind::NewLine;
                    token.end = this->position;
                }
            }
            this->last = token;
            return token;
        case (TokenKind::Tabulator):
        case (TokenKind::Plus):
            this->last = token;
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
    this->last = token;
    return token;
}
