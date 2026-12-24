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

public:
    explicit Parser(Lexer &lexer);
};
