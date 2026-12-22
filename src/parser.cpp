#include "parser.hpp"

void Parser::advance() {
    this->current = this->lexer.next();
}

Parser::Parser(Lexer &lexer) : lexer(lexer) {
    this->advance();
}
