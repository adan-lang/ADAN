//
// Created by lily on 12/23/26.
//

#include <catch2/catch_test_macros.hpp>

#include "lexer/lexer-helper.hh"
#include "lexer/lexer.hh"

static void expects(Lexer& lexer, const TokenKind kind) {
    const Token token = lexer.next();
    INFO(std::format("lexeme: \"{}\" on line {}:{}", token.lexeme, token.line, token.column));
    REQUIRE(std::string{get_token_name(token.kind)} == std::string{get_token_name(kind)});
}

TEST_CASE("Tokens match expectations", "[lexer]") {
    Lexer lexer{"local x = 42"};
    for (const auto kind : {
        TokenKind::Local, TokenKind::Identifier,
        TokenKind::Assign, TokenKind::Int,
    }) {
        expects(lexer, kind);
    }
}