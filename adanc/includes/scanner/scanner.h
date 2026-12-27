#pragma once

#include <cctype>
#include <cstddef>
#include <format>
#include <stdexcept>
#include <string_view>
#include <unordered_map>

#include "tokens.h"

const std::unordered_map<std::string_view, TokenClass> keywords = {
    {"local", TokenClass::Local},
    {"function", TokenClass::Function},
    {"if", TokenClass::If},
    {"while", TokenClass::While},
    {"for", TokenClass::For},
    {"and", TokenClass::And},
    {"or", TokenClass::Or},
    {"not", TokenClass::Not},
    {"in", TokenClass::In},
};

class Lexer {
    std::string_view source{};
    std::size_t position{};
    std::size_t line{1};
    std::size_t column{1};

public:
    explicit Lexer(
        const std::string_view _source,
        const std::size_t s_line = 1,
        const std::size_t s_column = 1
    ): source{_source}, line{s_line}, column{s_column} {}

    Token next();

private:

    [[nodiscard("Used for identifying if the scanner has scanned everything available.")]]
    bool is_end() {
        return position >= source.length();
    }

    [[nodiscard("Used for scanner look-ahead without adjusting the position in the source.")]]
    char peek(const std::size_t offset = 0) {
        return (position + offset >= source.length()) ? '\0' : source[position + offset];
    }

    static bool is_digit(const char character) {
        return std::isdigit(static_cast<unsigned char>(character));
    }

    // Letters, digits and underscores.
    static bool is_word(const char character) {
        return std::isalnum(static_cast<unsigned char>(character)) || character == '_';
    }

    void advance() {
        if (!is_end()) {
            if (source[position++] == '\n') {
                ++line;
                column = 1;
            } else ++column;
        }
    }

    void skip_trivia() {
        while (!is_end()) {
            while (std::isspace(static_cast<unsigned char>(peek()))) {
                advance();
            }

            if (peek() == ';' && peek(1) == '-' && peek(2) == '-' && peek(3) != '-') {
                const std::size_t s_line{line}, s_column{column};
                advance(); advance(); advance();

                bool ended{};
                while (!is_end()) {
                    if (peek() == '-' && peek(1) == '-' && peek(2) == ';') {
                        advance(); advance(); advance();
                        ended = true;
                        break;
                    }

                    advance();
                }

                if (!ended) {
                    // Unterminated multiline comment.
                    throw std::runtime_error(std::format("Unterminated multiline comment starting on line {}:{}", s_line, s_column));
                }
            } else if (peek() == ';') {
                while (!is_end() && peek() != '\n') {
                    advance();
                }
            } else break;
        }
    }

    [[nodiscard("Used for character escape sequences or allowing special characters in strings.")]]
    char escape_sequences(const char sequence) {
        switch (sequence) {
            case 'n':
                return '\n';
            case 'r':
                return '\r';
            case 't':
                return '\t';
            case '\\':
                return '\\';
            case '"':
                return '"';
            case '\'':
                return '\'';
            case '`':
                return '`';
            case '0':
                return '\0';
            case 'b':
                return '\b';
            case 'v':
                return '\v';
            default:
                // Unknown escape sequence.
                throw std::runtime_error(std::format("Unknown escape sequence: \"\\{}\" on line {}:{}", sequence, line, column));
        }
    }
};