#include "../src/parser.hpp"
#include <cassert>

void test_return_integer() {
    Lexer lexer("return 42");
    Parser parser(lexer);
    Program program = parser.parseProgram();

    assert(program.statements.size() == 1);
    
    auto *stmt = dynamic_cast<ReturnStmt *>(
        program.statements[0].get()
    );
    assert(stmt != nullptr);

    auto *expr = dynamic_cast<IntegerLiteralExpr *>(
        stmt->returnExpr.get()
    );
    assert(expr != nullptr);
    assert(expr->value == "42");
    assert(expr->begin == 7);
    assert(expr->end == 9);
}

void test_return_integer_from_binary_expr() {
    Lexer lexer("return 40 + 2");
    Parser parser(lexer);
    Program program = parser.parseProgram();

    assert(program.statements.size() == 1);

    auto *stmt = dynamic_cast<ReturnStmt *>(
        program.statements[0].get()
    );
    assert(stmt != nullptr);

    auto *expr = dynamic_cast<BinaryExpr *>(
        stmt->returnExpr.get()
    );
    assert(expr->left != nullptr);
    assert(expr->right != nullptr);
    assert(expr->op == Operator::Plus);
    assert(expr->begin == 7);
    assert(expr->end == 13);

    auto *left = dynamic_cast<IntegerLiteralExpr *>(
        expr->left.get() 
    );
    assert(left != nullptr);
    assert(left->value == "40");
    assert(left->begin == 7);
    assert(left->end == 9);

    auto *right = dynamic_cast<IntegerLiteralExpr *>(
        expr->right.get() 
    );
    assert(right != nullptr);
    assert(right->value == "2");
    assert(right->begin == 12);
    assert(right->end == 13);
}

int main() {
    test_return_integer();
    test_return_integer_from_binary_expr();
}
