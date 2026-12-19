#include "lexer.hpp"

void jumpToNextLiteral(std::string *source, std::size_t *position, std::size_t *size) {
    while ((*position < *size) && source->at(*position) == ' ') {
        (*position)++;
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

void consumeWhileSameKind(std::string *source, std::size_t *position, std::size_t *size, Token *token) {
    while (*position < *size) {
        char c = source->at(*position);
        if (getTokenKind(c) != token->kind) {
            return;
        }
        token->text += c;
        (*position)++;
    }
}

Token Lexer::next() {
    jumpToNextLiteral(&this->source, &this->position, &this->size);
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

    Token token = Token{
        .kind = getTokenKind(c),
        .text = {},
        .begin = begin,
        .end = this->position,
    };
   
    switch (token.kind) {
        case (TokenKind::LineFeed):
            token.kind = TokenKind::NewLine;
            return token;
        case (TokenKind::CarriageReturn):
            if (this->position < this->size) {
                if (this->source.at(this->position) == '\n') {
                    this->position++;
                    token.kind = TokenKind::NewLine;
                    token.end = this->position;
                }
            }
            return token;
        case (TokenKind::Tabulator):
        case (TokenKind::Plus):
            return token;
        case (TokenKind::IntegerLiteral):
            token.text += c;
            consumeWhileSameKind(&this->source, &this->position, &this->size, &token);
            token.end = this->position;
            break;
        case (TokenKind::Word):
            token.text += c;
            consumeWhileSameKind(&this->source, &this->position, &this->size, &token);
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
    return token;
}
