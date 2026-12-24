#include "parser.hpp"

void Parser::advance() {
    this->current = this->lexer.next();
}

std::unique_ptr<Expr> Parser::parsePrimary() {
    if (this->current.kind == TokenKind::IntegerLiteral) {
        auto expr = std::make_unique<IntegerLiteralExpr>(
                this->current.text,
                this->current.begin,
                this->current.end);
        this->advance();
        return expr;
    }
    return nullptr;
}

Parser::Parser(Lexer &lexer) : lexer(lexer) {
    this->advance();
}
