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

std::unique_ptr<Expr> Parser::parseExpression() {
    auto left = parsePrimary();
    if (!left) return nullptr;

    while (current.kind == TokenKind::Plus) {
        this->advance();
        auto right = parsePrimary();
        if (!right) return nullptr;
        left = std::make_unique<BinaryExpr>(
            Operator::Plus,
            std::move(left),
            std::move(right)
        );
    }

    return left;
}

Parser::Parser(Lexer &lexer) : lexer(lexer) {
    this->advance();
}
