#pragma once

#include <memory>
#include <string>
#include <cstddef>

enum class Operator {
    Plus,
};

struct Expr {
    std::size_t begin;
    std::size_t end;

    virtual ~Expr() = default;
};

struct IntegerLiteralExpr : Expr {
    std::string value;

    IntegerLiteralExpr(std::string value) : value(value) {}
};

struct BinaryExpr : Expr {
    Operator op;
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;

    BinaryExpr(std::unique_ptr<Expr> left, std::unique_ptr<Expr> right) { 
        left = std::move(left);
        right = std::move(right);
    }
};

class Stmt {

};

class ReturnStmt : Stmt {
    std::unique_ptr<Expr> returnExpr;
};
