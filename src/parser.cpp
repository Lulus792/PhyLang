#include "parser.hpp"
#include "lexer.hpp"
#include <stdexcept>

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

std::unique_ptr<Stmt> Parser::parseStatement() {
    if (this->current.kind == TokenKind::Return) {
        this->advance();
        auto expr = this->parseExpression();
        if (!expr) return nullptr;
        if (this->current.kind == TokenKind::NewLine || this->current.kind == TokenKind::EndOfFile) {
            if (this->current.kind == TokenKind::NewLine) {
                this->advance();
            }
            return std::make_unique<ReturnStmt>(std::move(expr));
        }
    }
    return nullptr;
}

Parser::Parser(Lexer &lexer) : lexer(lexer) {
    this->advance();
}

Program Parser::parseProgram() {
    Program program{};

    while (this->current.kind != TokenKind::EndOfFile) {
        if (this->current.kind == TokenKind::NewLine) {
            this->advance();
            continue;
        }
        auto stmt = this->parseStatement();
        if (!stmt) throw std::runtime_error("Expected a valid statement");
        program.statements.push_back(std::move(stmt));
    }
    return program;
}
