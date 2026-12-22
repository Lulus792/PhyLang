#pragma once

#include "lexer.hpp"

class Parser {
private:
    Lexer &lexer;
    Token current;

private:
    void advance();

public:
    explicit Parser(Lexer &lexer);
};
