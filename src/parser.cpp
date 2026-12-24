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
    if (this->current.kind != TokenKind::IntegerLiteral) {
        return nullptr;
    }
    std::unique_ptr<Expr> expr;
    auto left = std::make_unique<IntegerLiteralExpr>(
            this->current.text, 
            this->current.begin, this->
            current.end);
    this->advance();

    switch (this->current.kind) {
        case (TokenKind::Plus):
            this->advance();
            auto right = this->parsePrimary();
            expr = std::make_unique<BinaryExpr>(Operator::Plus, std::move(left), std::move(right));
            break;
        case (TokenKind::IntegerLiteral):
        case (TokenKind::Identifier):
            return nullptr;
    }
    return expr;
};

Parser::Parser(Lexer &lexer) : lexer(lexer) {
    this->advance();
}
