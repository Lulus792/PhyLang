#include "../src/lexer.hpp"

#include <cassert>

void expectToken(Lexer *lexer, TokenKind kind, std::string text, std::size_t begin, std::size_t end) {
    Token token = lexer->next();
    assert(token.kind == kind);
    assert(token.text == text);
    assert(token.begin == begin);
    assert(token.end == end);
}

void test_plus_with_spaces() {
    Lexer lexer("1 + 2");

    expectToken(&lexer, TokenKind::IntegerLiteral, "1", 0, 1);
    expectToken(&lexer, TokenKind::Plus, {}, 2, 3);
    expectToken(&lexer, TokenKind::IntegerLiteral, "2", 4, 5);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 5, 5);
}

void test_plus_plus() {
    Lexer lexer("++");

    expectToken(&lexer, TokenKind::Plus, {}, 0, 1);
    expectToken(&lexer, TokenKind::Plus, {}, 1, 2);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 2, 2);
}

void test_empty_string() {
    Lexer lexer("");

    expectToken(&lexer, TokenKind::EndOfFile, {}, 0, 0);
}

void test_one_space() {
    Lexer lexer(" ");

    expectToken(&lexer, TokenKind::EndOfFile, {}, 1, 1);
}

void test_addition() {
    Lexer lexer("40+2");

    expectToken(&lexer, TokenKind::IntegerLiteral, "40", 0, 2);
    expectToken(&lexer, TokenKind::Plus, {}, 2, 3);
    expectToken(&lexer, TokenKind::IntegerLiteral, "2", 3, 4);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 4, 4);
}

void test_exit() {
    Lexer lexer("exit");

    expectToken(&lexer, TokenKind::Exit, "exit", 0, 4);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 4, 4);
}

void test_exit_wrong() {
    Lexer lexer("exitx");

    expectToken(&lexer, TokenKind::Word, "exitx", 0, 5);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 5, 5);
}

void test_exit_line() {
    Lexer lexer("exit 40+2\n");

    expectToken(&lexer, TokenKind::Exit, "exit", 0, 4);
    expectToken(&lexer, TokenKind::IntegerLiteral, "40", 5, 7);
    expectToken(&lexer, TokenKind::Plus, {}, 7, 8);
    expectToken(&lexer, TokenKind::IntegerLiteral, "2", 8, 9);
    expectToken(&lexer, TokenKind::NewLine, {}, 9, 10);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 10, 10);
}

void test_newline() {
    Lexer lexer("exit\t42\r\nexit 7");
    expectToken(&lexer, TokenKind::Exit, "exit", 0, 4);
    expectToken(&lexer, TokenKind::Tabulator, {}, 4, 5);
    expectToken(&lexer, TokenKind::IntegerLiteral, "42", 5, 7);
    expectToken(&lexer, TokenKind::NewLine, {}, 7, 9);
    expectToken(&lexer, TokenKind::Exit, "exit", 9, 13);
    expectToken(&lexer, TokenKind::IntegerLiteral, "7", 14, 15);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 15, 15);
}

void test_indent_dedent() {
    Lexer lexer("a\n b\nc");

    expectToken(&lexer, TokenKind::Word, "a", 0, 1);
    expectToken(&lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(&lexer, TokenKind::Indent, {}, 2, 3);
    expectToken(&lexer, TokenKind::Word, "b", 3, 4);
    expectToken(&lexer, TokenKind::NewLine, {}, 4, 5);
    expectToken(&lexer, TokenKind::Dedent, {}, 5, 5);
    expectToken(&lexer, TokenKind::Word, "c", 5, 6);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 6, 6);
}

void test_indent_dedent_width_empty_line() {
    Lexer lexer("a\n    b\n        \n    c\nd");

    expectToken(&lexer, TokenKind::Word, "a", 0, 1);
    expectToken(&lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(&lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(&lexer, TokenKind::Word, "b", 6, 7);
    expectToken(&lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(&lexer, TokenKind::NewLine, {}, 16, 17);
    expectToken(&lexer, TokenKind::Word, "c", 21, 22);
    expectToken(&lexer, TokenKind::NewLine, {}, 22, 23);
    expectToken(&lexer, TokenKind::Dedent, {}, 23, 23);
    expectToken(&lexer, TokenKind::Word, "d", 23, 24);
    expectToken(&lexer, TokenKind::EndOfFile, {}, 24, 24);
}

int main() {
    test_plus_with_spaces();
    test_plus_plus();
    test_empty_string();
    test_one_space();
    test_addition();
    test_exit();
    test_exit_wrong();
    test_exit_line();
    test_newline();
    test_indent_dedent();
    test_indent_dedent_width_empty_line();
}
