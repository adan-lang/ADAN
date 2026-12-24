//
// Created by lily on 12/23/26.
//

#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "tokens.hh"

// Turns ADAN source text into Tokens, one at a time, with one token of lookahead.
//
//  - next() consumes and returns the next token.
//  - peek() returns the next token without consuming it.
//  - Once the input is exhausted, both keep returning Eof.
//  - Bad input yields a token of kind Error (lexeme = offending text) and lexing continues after it.
class Lexer {
public:
    explicit Lexer(std::string source);

    Token next();
    const Token &peek();

private:
    // One entry per open construct: the file itself, each template string, each ${ ... } inside one.
    struct Context {
        bool in_template; // true: reading raw template text; false: reading ordinary code
        int depth;        // unmatched '{' seen so far inside this code context
    };

    Token scan();
    Token scan_template();
    Token scan_number(int line, int column);
    Token scan_string(char quote, int line, int column);
    std::optional<Token> skip_trivia(); // whitespace + comments; returns an Error for an unterminated block comment

    bool at_end() const;
    char cur(std::size_t offset = 0) const;
    char advance();
    bool match(char expected);

    std::string src_;
    std::size_t pos_{};
    int line_{1};
    int column_{1};

    std::optional<Token> peeked_;
    std::vector<Context> contexts_{{false, 0}};
};
