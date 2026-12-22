#include "../src/lexer.hpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <source_location>

void expectToken(Lexer &lexer, TokenKind kind, std::string text,
                 std::size_t begin, std::size_t end,
                 std::source_location where = std::source_location::current()) {
    const Token actual = lexer.next();
    if (actual.kind == kind && actual.text == text &&
        actual.begin == begin && actual.end == end) {
        return;
    }

    std::cerr << where.file_name() << ':' << where.line() << '\n'
              << "  Erwartet: kind=" << static_cast<int>(kind)
              << " text=" << std::quoted(text)
              << " [" << begin << ',' << end << ")\n"
              << "  Bekommen: kind=" << static_cast<int>(actual.kind)
              << " text=" << std::quoted(actual.text)
              << " [" << actual.begin << ',' << actual.end << ")\n";
    std::abort();
}

void test_plus_with_spaces() {
    Lexer lexer("1 + 2");

    expectToken(lexer, TokenKind::IntegerLiteral, "1", 0, 1);
    expectToken(lexer, TokenKind::Plus, {}, 2, 3);
    expectToken(lexer, TokenKind::IntegerLiteral, "2", 4, 5);
    expectToken(lexer, TokenKind::EndOfFile, {}, 5, 5);
}

void test_plus_plus() {
    Lexer lexer("++");

    expectToken(lexer, TokenKind::Plus, {}, 0, 1);
    expectToken(lexer, TokenKind::Plus, {}, 1, 2);
    expectToken(lexer, TokenKind::EndOfFile, {}, 2, 2);
}

void test_empty_string() {
    Lexer lexer("");

    expectToken(lexer, TokenKind::EndOfFile, {}, 0, 0);
}

void test_one_space() {
    Lexer lexer(" ");

    expectToken(lexer, TokenKind::EndOfFile, {}, 1, 1);
}

void test_addition() {
    Lexer lexer("40+2");

    expectToken(lexer, TokenKind::IntegerLiteral, "40", 0, 2);
    expectToken(lexer, TokenKind::Plus, {}, 2, 3);
    expectToken(lexer, TokenKind::IntegerLiteral, "2", 3, 4);
    expectToken(lexer, TokenKind::EndOfFile, {}, 4, 4);
}

void test_return() {
    Lexer lexer("return");

    expectToken(lexer, TokenKind::Return, "return", 0, 6);
    expectToken(lexer, TokenKind::EndOfFile, {}, 6, 6);
}

void test_return_wrong() {
    Lexer lexer("returnx");

    expectToken(lexer, TokenKind::Identifier, "returnx", 0, 7);
    expectToken(lexer, TokenKind::EndOfFile, {}, 7, 7);
}

void test_return_line() {
    Lexer lexer("return 40+2\n");

    expectToken(lexer, TokenKind::Return, "return", 0, 6);
    expectToken(lexer, TokenKind::IntegerLiteral, "40", 7, 9);
    expectToken(lexer, TokenKind::Plus, {}, 9, 10);
    expectToken(lexer, TokenKind::IntegerLiteral, "2", 10, 11);
    expectToken(lexer, TokenKind::NewLine, {}, 11, 12);
    expectToken(lexer, TokenKind::EndOfFile, {}, 12, 12);
}

void test_newline() {
    Lexer lexer("return\t42\r\nreturn 7");
    expectToken(lexer, TokenKind::Return, "return", 0, 6);
    expectToken(lexer, TokenKind::IntegerLiteral, "42", 7, 9);
    expectToken(lexer, TokenKind::NewLine, {}, 9, 11);
    expectToken(lexer, TokenKind::Return, "return", 11, 17);
    expectToken(lexer, TokenKind::IntegerLiteral, "7", 18, 19);
    expectToken(lexer, TokenKind::EndOfFile, {}, 19, 19);
}

void test_indent_dedent() {
    Lexer lexer("a\n b\nc");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 3);
    expectToken(lexer, TokenKind::Identifier, "b", 3, 4);
    expectToken(lexer, TokenKind::NewLine, {}, 4, 5);
    expectToken(lexer, TokenKind::Dedent, {}, 5, 5);
    expectToken(lexer, TokenKind::Identifier, "c", 5, 6);
    expectToken(lexer, TokenKind::EndOfFile, {}, 6, 6);
}

void test_indent_dedent_width_empty_line() {
    Lexer lexer("a\n    b\n        \n    c\nd");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::NewLine, {}, 16, 17);
    expectToken(lexer, TokenKind::Identifier, "c", 21, 22);
    expectToken(lexer, TokenKind::NewLine, {}, 22, 23);
    expectToken(lexer, TokenKind::Dedent, {}, 23, 23);
    expectToken(lexer, TokenKind::Identifier, "d", 23, 24);
    expectToken(lexer, TokenKind::EndOfFile, {}, 24, 24);
}

void test_multiple_dedents_in_one() {
    Lexer lexer("a\n    b\n        c\nd");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::Indent, {}, 12, 16);
    expectToken(lexer, TokenKind::Identifier, "c", 16, 17);
    expectToken(lexer, TokenKind::NewLine, {}, 17, 18);
    expectToken(lexer, TokenKind::Dedent, {}, 18, 18);
    expectToken(lexer, TokenKind::Dedent, {}, 18, 18);
    expectToken(lexer, TokenKind::Identifier, "d", 18, 19);
    expectToken(lexer, TokenKind::EndOfFile, {}, 19, 19);
}

void test_correct_amount_of_dedent() {
    Lexer lexer("a\n  b\n     c\n         d\n  e\n  f\ng");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 4);
    expectToken(lexer, TokenKind::Identifier, "b", 4, 5);
    expectToken(lexer, TokenKind::NewLine, {}, 5, 6);
    expectToken(lexer, TokenKind::Indent, {}, 8, 11);
    expectToken(lexer, TokenKind::Identifier, "c", 11, 12);
    expectToken(lexer, TokenKind::NewLine, {}, 12, 13);
    expectToken(lexer, TokenKind::Indent, {}, 18, 22);
    expectToken(lexer, TokenKind::Identifier, "d", 22, 23);
    expectToken(lexer, TokenKind::NewLine, {}, 23, 24);
    expectToken(lexer, TokenKind::Dedent, {}, 26, 26);
    expectToken(lexer, TokenKind::Dedent, {}, 26, 26);
    expectToken(lexer, TokenKind::Identifier, "e", 26, 27);
    expectToken(lexer, TokenKind::NewLine, {}, 27, 28);
    expectToken(lexer, TokenKind::Identifier, "f", 30, 31);
    expectToken(lexer, TokenKind::NewLine, {}, 31, 32);
    expectToken(lexer, TokenKind::Dedent, {}, 32, 32);
    expectToken(lexer, TokenKind::Identifier, "g", 32, 33);
    expectToken(lexer, TokenKind::EndOfFile, {}, 33, 33);
}

void test_dedent_before_eof() {
    Lexer lexer("a\n    b");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::Dedent, {}, 7, 7);
    expectToken(lexer, TokenKind::EndOfFile, {}, 7, 7);
}

void test_invalid_dedent() {
    Lexer lexer("a\n    b\n  c");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::InvalidIndentation, {}, 8, 10);
}

void test_invalid_character() {
    Lexer lexer("~");

    expectToken(lexer, TokenKind::InvalidCharacter, "~", 0, 1);
}

void test_blank_line_width_tab() {
    Lexer lexer("a\n    b\n\t\n    c\nd");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::NewLine, {}, 9, 10);
    expectToken(lexer, TokenKind::Identifier, "c", 14, 15);
    expectToken(lexer, TokenKind::NewLine, {}, 15, 16);
    expectToken(lexer, TokenKind::Dedent, {}, 16, 16);
    expectToken(lexer, TokenKind::Identifier, "d", 16, 17);
    expectToken(lexer, TokenKind::EndOfFile, {}, 17, 17);
}

void test_tab_as_indent() {
    Lexer lexer("a\n    b\n\tc\n");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::Identifier, "c", 9, 10);
    expectToken(lexer, TokenKind::NewLine, {}, 10, 11);
    expectToken(lexer, TokenKind::Dedent, {}, 11, 11);
    expectToken(lexer, TokenKind::EndOfFile, {}, 11, 11);
}

void test_tab_as_indent_then_dedent() {
    Lexer lexer("a\n\tb\nc");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 3);
    expectToken(lexer, TokenKind::Identifier, "b", 3, 4);
    expectToken(lexer, TokenKind::NewLine, {}, 4, 5);
    expectToken(lexer, TokenKind::Dedent, {}, 5, 5);
    expectToken(lexer, TokenKind::Identifier, "c", 5, 6);
    expectToken(lexer, TokenKind::EndOfFile, {}, 6, 6);
}

void test_tab_causes_dedent() {
    Lexer lexer("a\n    b\n        c\n\td\n    e\nf");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::Indent, {}, 12, 16);
    expectToken(lexer, TokenKind::Identifier, "c", 16, 17);
    expectToken(lexer, TokenKind::NewLine, {}, 17, 18);
    expectToken(lexer, TokenKind::Dedent, {}, 19, 19);
    expectToken(lexer, TokenKind::Identifier, "d", 19, 20);
    expectToken(lexer, TokenKind::NewLine, {}, 20, 21);
    expectToken(lexer, TokenKind::Identifier, "e", 25, 26);
    expectToken(lexer, TokenKind::NewLine, {}, 26, 27);
    expectToken(lexer, TokenKind::Dedent, {}, 27, 27);
    expectToken(lexer, TokenKind::Identifier, "f", 27, 28);
    expectToken(lexer, TokenKind::EndOfFile, {}, 28, 28);
}

void test_two_tabs_match_eight_spaces() {
    Lexer lexer("a\n        b\n\t\tc");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 10);
    expectToken(lexer, TokenKind::Identifier, "b", 10, 11);
    expectToken(lexer, TokenKind::NewLine, {}, 11, 12);
    expectToken(lexer, TokenKind::Identifier, "c", 14, 15);
    expectToken(lexer, TokenKind::Dedent, {}, 15, 15);
    expectToken(lexer, TokenKind::EndOfFile, {}, 15, 15);
}

void test_nested_tab_indentation() {
    Lexer lexer("a\n    b\n\t\tc");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::Indent, {}, 9, 10);
    expectToken(lexer, TokenKind::Identifier, "c", 10, 11);
    expectToken(lexer, TokenKind::Dedent, {}, 11, 11);
    expectToken(lexer, TokenKind::Dedent, {}, 11, 11);
    expectToken(lexer, TokenKind::EndOfFile, {}, 11, 11);
}

void test_mixed_indentation_crossing() {
    Lexer lexer("a\n    b\n  \t  c");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 6);
    expectToken(lexer, TokenKind::Identifier, "b", 6, 7);
    expectToken(lexer, TokenKind::NewLine, {}, 7, 8);
    expectToken(lexer, TokenKind::Indent, {}, 10, 13);
    expectToken(lexer, TokenKind::Identifier, "c", 13, 14);
    expectToken(lexer, TokenKind::Dedent, {}, 14, 14);
    expectToken(lexer, TokenKind::Dedent, {}, 14, 14);
    expectToken(lexer, TokenKind::EndOfFile, {}, 14, 14);
}

void test_invalid_mixed_indentation() {
    Lexer lexer("a\n        b\n\t c");

    expectToken(lexer, TokenKind::Identifier, "a", 0, 1);
    expectToken(lexer, TokenKind::NewLine, {}, 1, 2);
    expectToken(lexer, TokenKind::Indent, {}, 2, 10);
    expectToken(lexer, TokenKind::Identifier, "b", 10, 11);
    expectToken(lexer, TokenKind::NewLine, {}, 11, 12);
    expectToken(lexer, TokenKind::InvalidIndentation, {}, 12, 14);
    expectToken(lexer, TokenKind::Identifier, "c", 14, 15);
    expectToken(lexer, TokenKind::Dedent, {}, 15, 15);
    expectToken(lexer, TokenKind::EndOfFile, {}, 15, 15);
}

void test_variable_reading() {
    Lexer lexer("return1 variable42 _value 42 return");

    expectToken(lexer, TokenKind::Identifier, "return1", 0, 7);
    expectToken(lexer, TokenKind::Identifier, "variable42", 8, 18);
    expectToken(lexer, TokenKind::Identifier, "_value", 19, 25);
    expectToken(lexer, TokenKind::IntegerLiteral, "42", 26, 28);
    expectToken(lexer, TokenKind::Return, "return", 29, 35);
    expectToken(lexer, TokenKind::EndOfFile, {}, 35, 35);
}

int main() {
    test_plus_with_spaces();
    test_plus_plus();
    test_empty_string();
    test_one_space();
    test_addition();
    test_return();
    test_return_wrong();
    test_return_line();
    test_newline();
    test_indent_dedent();
    test_indent_dedent_width_empty_line();
    test_multiple_dedents_in_one();
    test_correct_amount_of_dedent();
    test_dedent_before_eof();
    test_invalid_dedent();
    test_invalid_character();
    test_blank_line_width_tab();
    test_tab_as_indent();
    test_tab_as_indent_then_dedent();
    test_tab_causes_dedent();
    test_two_tabs_match_eight_spaces();
    test_nested_tab_indentation();
    test_mixed_indentation_crossing();
    test_invalid_mixed_indentation();
    test_variable_reading();
}
