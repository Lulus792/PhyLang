#pragma once

#include "lexer.hpp"
#include <memory>

struct Expr {
    virtual ~Expr() = default;
};

struct IntegerLiteralExpr : Expr {
    std::string value;
};

struct BinaryExpr : Expr {
    TokenKind op;
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;
};
