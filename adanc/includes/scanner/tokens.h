#pragma once

#include <cstdint>
#include <format>
#include <string>

#include "colors.h"
#include "scanner-helpers.h"

enum class TokenClass : std::uint8_t {
    Identifier, Eof,

    /* Literals */  Integer,   Float,     String,     Boolean,

    /* Symbols */   Plus,      Minus,     Multiply,   Divide,
                    PlusAS,    MinusAS,   MultiplyAS, DivideAS,

                    Increment, Decrement,

                    Greater,   Less,      GreaterEQ,  LessEQ,
                    Assign,    Equal,

                    LParen,    RParen,    LBrace,     RBrace,

                    Comma,

                    Arrow,     BackArrow,

    /* Keywords */  Local,     Function,
                    If,        While,     For,
                    And,       Or,        Not,
                    In,
};

struct Token {
    TokenClass token_class;
    std::string lexeme;

    std::size_t line{};
    std::size_t column{};

    [[nodiscard("Used for getting a string literal version of a token.")]]
    std::string to_string(const bool pretty_print = false) const {
        if (pretty_print) {
            return std::format(
                "Token {{\n"
                "    class: {}{}{},\n"
                "    lexeme: {}\"{}\"{},\n"
                "    line: {}{}{},\n"
                "    column: {}{}{}\n"
                "}}",

                Colors::PastelPurple, token_class_name(token_class), Colors::Clear,
                Colors::PastelGreen,  lexeme, Colors::Clear,
                Colors::PastelOrange, line,   Colors::Clear,
                Colors::PastelOrange, column, Colors::Clear
            );
        } else {
            return std::format(
                "Token {{ class: {}{}{}, lexeme: {}\"{}\"{}, line: {}{}{}, column: {}{}{} }}",

                Colors::PastelPurple, token_class_name(token_class), Colors::Clear,
                Colors::PastelGreen,  lexeme, Colors::Clear,
                Colors::PastelOrange, line,   Colors::Clear,
                Colors::PastelOrange, column, Colors::Clear
            );
        }
    }
};