#pragma once

#include <memory>
#include <utility>
#include <string>
#include <cstddef>
#include <vector>

enum class Operator {
    Plus,
};

struct Expr {
    std::size_t begin;
    std::size_t end;

    Expr(std::size_t begin, std::size_t end) : begin(begin), end(end) {}
    virtual ~Expr() = default;
};

struct IntegerLiteralExpr : Expr {
    std::string value;

    explicit IntegerLiteralExpr(std::string value,
                                std::size_t begin,
                                std::size_t end) 
                        : Expr(begin, end), value(std::move(value)){}
};

struct BinaryExpr : Expr {
    Operator op;
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;

    BinaryExpr(Operator op, 
               std::unique_ptr<Expr> left, 
               std::unique_ptr<Expr> right) 
        : Expr(left->begin, right->end), op(op), left(std::move(left)), right(std::move(right)) {}
};

struct Stmt {
    virtual ~Stmt() = default;
};

struct ReturnStmt : Stmt {
    std::unique_ptr<Expr> returnExpr;

    ReturnStmt(std::unique_ptr<Expr> returnExpr) : returnExpr(std::move(returnExpr)) {}
};

struct Program {
    std::vector<std::unique_ptr<Stmt>> statements{};
};
