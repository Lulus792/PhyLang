#include "parser.hpp"

void Parser::advance() {
    this->current = this->lexer.next();
}

std::unique_ptr<Expr> Parser::parsePrimary() {
    if (this->current.kind == TokenKind::IntegerLiteral) {
        std::unique_ptr<Expr> expr = std::make_unique<IntegerLiteralExpr>(this->current.text);
        this->advance();
        return expr;
    }
    return nullptr;
}

Parser::Parser(Lexer &lexer) : lexer(lexer) {
    this->advance();
}
