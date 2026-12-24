#pragma once

#include "lexer.hpp"
#include "ast.hpp"

class Parser {
private:
    Lexer &lexer;
    Token current;

private:
    void advance();
    std::unique_ptr<Expr> parsePrimary();
    std::unique_ptr<Expr> parseExpression();
    std::unique_ptr<Stmt> parseStatement();

public:
    explicit Parser(Lexer &lexer);
    Program parseProgram();
};
