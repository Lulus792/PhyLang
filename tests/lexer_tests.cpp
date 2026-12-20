#include "../src/lexer.hpp"

#include <cassert>

void test_plus_with_spaces() {
    Lexer lexer("1 + 2");

    const Token zahl1 = lexer.next();
    assert(zahl1.kind == TokenKind::IntegerLiteral);
    assert(zahl1.text == "1");
    assert(zahl1.begin == 0);
    assert(zahl1.end == 1);

    const Token plus =  lexer.next();
    assert(plus.kind == TokenKind::Plus);
    assert(plus.begin == 2);
    assert(plus.end == 3);

    const Token zahl2 = lexer.next();
    assert(zahl2.kind == TokenKind::IntegerLiteral);
    assert(zahl2.text == "2");
    assert(zahl2.begin == 4);
    assert(zahl2.end == 5);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 5);
    assert(eof.end == 5);
}

void test_plus_plus() {
    Lexer lexer("++");

    const Token plus1 =  lexer.next();
    assert(plus1.kind == TokenKind::Plus);
    assert(plus1.begin == 0);
    assert(plus1.end == 1);

    const Token plus2 =  lexer.next();
    assert(plus2.kind == TokenKind::Plus);
    assert(plus2.begin == 1);
    assert(plus2.end == 2);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 2);
    assert(eof.end == 2);
}

void test_empty_string() {
    Lexer lexer("");

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 0);
    assert(eof.end == 0);
}

void test_one_space() {
    Lexer lexer(" ");

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 1);
    assert(eof.end == 1);
}

void test_addition() {
    Lexer lexer("40+2");

    const Token zahl1 = lexer.next();
    assert(zahl1.kind == TokenKind::IntegerLiteral);
    assert(zahl1.text == "40");
    assert(zahl1.begin == 0);
    assert(zahl1.end == 2);

    const Token plus = lexer.next();
    assert(plus.kind == TokenKind::Plus);
    assert(plus.begin == 2);
    assert(plus.end == 3);

    const Token zahl2 = lexer.next();
    assert(zahl2.kind == TokenKind::IntegerLiteral);
    assert(zahl2.text == "2");
    assert(zahl2.begin == 3);
    assert(zahl2.end == 4);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 4);
    assert(eof.end == 4);
}

void test_exit() {
    Lexer lexer("exit");

    const Token exit = lexer.next();
    assert(exit.kind == TokenKind::Exit);
    assert(exit.begin == 0);
    assert(exit.end == 4);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 4);
    assert(eof.end == 4);
}

void test_exit_wrong() {
    Lexer lexer("exitx");

    const Token none = lexer.next();
    assert(none.kind == TokenKind::Word);
    assert(none.begin == 0);
    assert(none.end == 5);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 5);
    assert(eof.end == 5);
}

void test_exit_line() {
    Lexer lexer("exit 40+2\n");

    const Token exit = lexer.next();
    assert(exit.kind == TokenKind::Exit);
    assert(exit.begin == 0);
    assert(exit.end == 4);

    const Token zahl1 = lexer.next();
    assert(zahl1.kind == TokenKind::IntegerLiteral);
    assert(zahl1.text == "40");
    assert(zahl1.begin == 5);
    assert(zahl1.end == 7);

    const Token plus = lexer.next();
    assert(plus.kind == TokenKind::Plus);
    assert(plus.begin == 7);
    assert(plus.end == 8);

    const Token zahl2 = lexer.next();
    assert(zahl2.kind == TokenKind::IntegerLiteral);
    assert(zahl2.text == "2");
    assert(zahl2.begin == 8);
    assert(zahl2.end == 9);

    const Token lineFeed = lexer.next();
    assert(lineFeed.kind == TokenKind::NewLine);
    assert(lineFeed.begin == 9);
    assert(lineFeed.end == 10);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 10);
    assert(eof.end == 10);
}

void test_newline() {
    Lexer lexer("exit\t42\r\nexit 7");

    const Token exit1 = lexer.next();
    assert(exit1.kind == TokenKind::Exit);
    assert(exit1.begin == 0);
    assert(exit1.end == 4);

    const Token tabulator = lexer.next();
    assert(tabulator.kind == TokenKind::Tabulator);
    assert(tabulator.begin == 4);
    assert(tabulator.end == 5);

    const Token zahl1 = lexer.next();
    assert(zahl1.kind == TokenKind::IntegerLiteral);
    assert(zahl1.text == "42");
    assert(zahl1.begin == 5);
    assert(zahl1.end == 7);

    const Token newline = lexer.next();
    assert(newline.kind == TokenKind::NewLine);
    assert(newline.begin == 7);
    assert(newline.end == 9);

    const Token exit2 = lexer.next();
    assert(exit2.kind == TokenKind::Exit);
    assert(exit2.begin == 9);
    assert(exit2.end == 13);

    const Token zahl2 = lexer.next();
    assert(zahl2.kind == TokenKind::IntegerLiteral);
    assert(zahl2.text == "7");
    assert(zahl2.begin == 14);
    assert(zahl2.end == 15);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 15);
    assert(eof.end == 15);
}

void test_indent_dedent() {
    Lexer lexer("a\n b\nc");

    Token word1 = lexer.next();
    assert(word1.kind == TokenKind::Word);
    assert(word1.text == "a");
    assert(word1.begin == 0);
    assert(word1.end == 1);

    Token newline1 = lexer.next();
    assert(newline1.kind == TokenKind::NewLine);
    assert(newline1.begin == 1);
    assert(newline1.end == 2);

    Token indent = lexer.next();
    assert(indent.kind == TokenKind::Indent);
    assert(indent.begin == 2);
    assert(indent.end == 3);

    Token word2 = lexer.next();
    assert(word2.kind == TokenKind::Word);
    assert(word2.text == "b");
    assert(word2.begin == 3);
    assert(word2.end == 4);

    Token newline2 = lexer.next();
    assert(newline2.kind == TokenKind::NewLine);
    assert(newline2.begin == 4);
    assert(newline2.end == 5);

    Token dedent = lexer.next();
    assert(dedent.kind == TokenKind::Dedent);
    assert(dedent.begin == 5);
    assert(dedent.end == 5);

    Token word3 = lexer.next();
    assert(word3.kind == TokenKind::Word);
    assert(word3.text == "c");
    assert(word3.begin == 5);
    assert(word3.end == 6);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 6);
    assert(eof.end == 6);
}

void test_indent_dedent_width_empty_line() {
    Lexer lexer("a\n    b\n        \n    c\nd");

    Token word1 = lexer.next();
    assert(word1.kind == TokenKind::Word);
    assert(word1.text == "a");
    assert(word1.begin == 0);
    assert(word1.end == 1);

    Token newline1 = lexer.next();
    assert(newline1.kind == TokenKind::NewLine);
    assert(newline1.begin == 1);
    assert(newline1.end == 2);

    Token indent = lexer.next();
    assert(indent.kind == TokenKind::Indent);
    assert(indent.begin == 2);
    assert(indent.end == 6);

    Token word2 = lexer.next();
    assert(word2.kind == TokenKind::Word);
    assert(word2.text == "b");
    assert(word2.begin == 6);
    assert(word2.end == 7);

    Token newline2 = lexer.next();
    assert(newline2.kind == TokenKind::NewLine);
    assert(newline2.begin == 7);
    assert(newline2.end == 8);

    Token newline3 = lexer.next();
    assert(newline3.kind == TokenKind::NewLine);
    assert(newline3.begin == 16);
    assert(newline3.end == 17);

    Token word3 = lexer.next();
    assert(word3.kind == TokenKind::Word);
    assert(word3.text == "c");
    assert(word3.begin == 21);
    assert(word3.end == 22);

    Token newline4 = lexer.next();
    assert(newline4.kind == TokenKind::NewLine);
    assert(newline4.begin == 22);
    assert(newline4.end == 23);

    Token dedent = lexer.next();
    assert(dedent.kind == TokenKind::Dedent);
    assert(dedent.begin == 23);
    assert(dedent.end == 23);


    Token word4 = lexer.next();
    assert(word4.kind == TokenKind::Word);
    assert(word4.text == "d");
    assert(word4.begin == 23);
    assert(word4.end == 24);

    const Token eof = lexer.next();
    assert(eof.kind == TokenKind::EndOfFile);
    assert(eof.begin == 24);
    assert(eof.end == 24);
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
