#include "scanner.h"

#include <cstddef>
#include <format>
#include <stdexcept>

#include "tokens.h"

Token Lexer::next() {
    skip_trivia();

    std::size_t s_line{line};
    std::size_t s_column{column};

    if (is_end()) {
        return Token{.token_class = TokenClass::Eof, .lexeme = "", .line = s_line, .column = s_column};
    }

    switch (const auto current{peek()}) {
        case '+':
            advance();
            if (peek() == '+') {
                advance();
                return Token{.token_class = TokenClass::Increment, .lexeme = "++", .line = s_line, .column = s_column};
            }

            if (peek() == '=') {
                advance();
                return Token{.token_class = TokenClass::PlusAS, .lexeme = "+=", .line = s_line, .column = s_column};
            }

            return Token{.token_class = TokenClass::Plus, .lexeme = "+", .line = s_line, .column = s_column};
        case '-':
            advance();
            if (peek() == '-') {
                advance();
                return Token{.token_class = TokenClass::Decrement, .lexeme = "--", .line = s_line, .column = s_column};
            }

            if (peek() == '=') {
                advance();
                return Token{.token_class = TokenClass::MinusAS, .lexeme = "-=", .line = s_line, .column = s_column};
            }

            if (peek() == '>') {
                advance();
                return Token{.token_class = TokenClass::Arrow, .lexeme = "->", .line = s_line, .column = s_column};
            }

            return Token{.token_class = TokenClass::Minus, .lexeme = "-", .line = s_line, .column = s_column};
        case '*':
            advance();
            if (peek() == '=') {
                advance();
                return Token{.token_class = TokenClass::MultiplyAS, .lexeme = "*=", .line = s_line, .column = s_column};
            }

            return Token{.token_class = TokenClass::Multiply, .lexeme = "*", .line = s_line, .column = s_column};
        case '/':
            advance();
            if (peek() == '=') {
                advance();
                return Token{.token_class = TokenClass::DivideAS, .lexeme = "/=", .line = s_line, .column = s_column};
            }

            return Token{.token_class = TokenClass::Divide, .lexeme = "/", .line = s_line, .column = s_column};
        case '>':
            advance();
            if (peek() == '=') {
                advance();
                return Token{.token_class = TokenClass::GreaterEQ, .lexeme = ">=", .line = s_line, .column = s_column};
            }

            return Token{.token_class = TokenClass::Greater, .lexeme = ">", .line = s_line, .column = s_column};
        case '<':
            advance();
            if (peek() == '=') {
                advance();
                return Token{.token_class = TokenClass::LessEQ, .lexeme = "<=", .line = s_line, .column = s_column};
            }

            if (peek() == '-') {
                advance();
                return Token{.token_class = TokenClass::BackArrow, .lexeme = "<-", .line = s_line, .column = s_column};
            }

            return Token{.token_class = TokenClass::Less, .lexeme = "<", .line = s_line, .column = s_column};
        case '=':
            advance();
            if (peek() == '=') {
                advance();
                return Token{.token_class = TokenClass::Equal, .lexeme = "==", .line = s_line, .column = s_column};
            }

            return Token{.token_class = TokenClass::Assign, .lexeme = "=", .line = s_line, .column = s_column};
        case '(':
            advance();
            return Token{.token_class = TokenClass::LParen, .lexeme = "(", .line = s_line, .column = s_column};
        case ')':
            advance();
            return Token{.token_class = TokenClass::RParen, .lexeme = ")", .line = s_line, .column = s_column};
        case '{':
            advance();
            return Token{.token_class = TokenClass::LBrace, .lexeme = "{", .line = s_line, .column = s_column};
        case '}':
            advance();
            return Token{.token_class = TokenClass::RBrace, .lexeme = "}", .line = s_line, .column = s_column};
        case ',':
            advance();
            return Token{.token_class = TokenClass::Comma, .lexeme = ",", .line = s_line, .column = s_column};
        default:
            if (is_digit(current)) {
                const std::size_t start{position};
                bool is_float{};
                while (!is_end()) {
                    if (is_digit(peek())) {
                        advance();
                    } else if (peek() == '.' && !is_float && is_digit(peek(1))) {
                        is_float = true;
                        advance();
                    } else if (peek() == '_') {
                        // Underscores must have a digit on both sides.
                        std::size_t count{1};
                        while (peek(count) == '_') ++count;
                        if (!is_digit(peek(count))) break;

                        for (std::size_t i{}; i < count; ++i) {
                            advance();
                        }
                    } else break;
                }

                if (is_word(peek())) {
                    while (is_word(peek())) {
                        advance();
                    }

                    // Invalid number.
                    throw std::runtime_error(std::format("Invalid number: \"{}\" on line {}:{}", source.substr(start, position - start), s_line, s_column));
                }

                std::string value{source.substr(start, position - start)};
                std::erase(value, '_');
                return Token{.token_class = is_float ? TokenClass::Float : TokenClass::Integer, .lexeme = std::move(value), .line = s_line, .column = s_column};
            }

            if (current == '"' || current == '\'')
            {
                const char delimeter{current};
                advance();

                std::string contents;
                while (!is_end() && peek() != delimeter)
                {
                    if (peek() == '\\')
                    {
                        advance();
                        if (is_end()) break;

                        contents += escape_sequences(peek());
                        advance();
                    }
                    else
                    {
                        contents += peek();
                        advance();
                    }
                }

                if (is_end())
                {
                    // Unterminated string literal.
                    throw std::runtime_error(std::format("Unterminated string literal on line {}:{}", s_line, s_column));
                }

                advance();
                return Token{.token_class = TokenClass::String, .lexeme = contents, .line = s_line, .column = s_column};
            }

            for (const auto& [literal, token_class] : keywords) {
                const std::size_t end = position + literal.length();
                const bool at_boundary = end >= source.length() || !is_word(source[end]);
                if (literal == source.substr(position, literal.length()) && at_boundary) {
                    for (std::size_t i{}; i < literal.length(); ++i) {
                        advance();
                    }

                    return Token{.token_class = token_class, .lexeme = std::string(literal), .line = s_line, .column = s_column};
                }
            }

            if (is_word(current)) {
                const auto start{position};
                while (is_word(peek())) {
                    advance();
                }

                std::string value{source.substr(start, position - start)};
                if (value == "true" || value == "false") {
                    return Token{.token_class = TokenClass::Boolean, .lexeme = std::move(value), .line = s_line, .column = s_column};
                }

                return Token{.token_class = TokenClass::Identifier, .lexeme = std::move(value), .line = s_line, .column = s_column};
            }

            // Unexpected character.
            throw std::runtime_error(std::format("Unexpected character: {:?} on line {}:{}", current, s_line, s_column));
    }
}