//
// Created by lily on 12/23/26.
//

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "lexer/lexer-helper.hh"
#include "lexer/lexer.hh"

static void expects(Lexer& lexer, const TokenKind kind) {
    const Token token = lexer.next();
    INFO(std::format("lexeme: \"{}\" on line {}:{}", token.lexeme, token.line, token.column));
    REQUIRE(std::string{get_token_name(token.kind)} == std::string{get_token_name(kind)});
}

// Lexes the whole source (everything before Eof). Fails the test if the lexer never reaches Eof.
static std::vector<Token> lex_all(std::string source) {
    Lexer lexer{std::move(source)};
    std::vector<Token> tokens;
    for (int i = 0; i < 100000; ++i) {
        Token token = lexer.next();
        if (token.kind == TokenKind::Eof) return tokens;
        tokens.push_back(std::move(token));
    }
    FAIL("lexer never reached Eof");
    return tokens;
}

static std::vector<TokenKind> kinds_of(const std::string& source) {
    std::vector<TokenKind> kinds;
    for (const Token& token : lex_all(source)) kinds.push_back(token.kind);
    return kinds;
}

static std::string describe(const std::vector<TokenKind>& kinds) {
    std::string out;
    for (const TokenKind kind : kinds) out += get_token_name(kind) + " ";
    return out;
}

// Checks that `source` lexes to exactly `expected` (and then Eof).
static void check_kinds(const std::string& source, const std::vector<TokenKind>& expected) {
    const std::vector<TokenKind> actual = kinds_of(source);
    INFO("source:   " << source);
    INFO("expected: " << describe(expected));
    INFO("actual:   " << describe(actual));
    CHECK(actual == expected);
}

// Checks that `source` is exactly one token of the given kind and lexeme.
static void check_single(const std::string& source, const TokenKind kind, const std::string& lexeme) {
    const std::vector<Token> tokens = lex_all(source);
    INFO("source: " << source);
    REQUIRE(tokens.size() == 1);
    CHECK(std::string{get_token_name(tokens[0].kind)} == std::string{get_token_name(kind)});
    CHECK(tokens[0].kind == kind);
    CHECK(tokens[0].lexeme == lexeme);
}

struct Case {
    const char* source;
    TokenKind kind;
};

TEST_CASE("Tokens match expectations", "[lexer]") {
    Lexer lexer{"local x = 42"};
    for (const auto kind : {
        TokenKind::Local, TokenKind::Identifier,
        TokenKind::Assign, TokenKind::Int,
    }) {
        expects(lexer, kind);
    }
}

TEST_CASE("Keywords and identifiers", "[lexer]") {
    SECTION("keywords") {
        const Case cases[] = {
            {"local", TokenKind::Local}, {"function", TokenKind::Function},
            {"for", TokenKind::For}, {"in", TokenKind::In},
            {"while", TokenKind::While}, {"if", TokenKind::If},
            {"and", TokenKind::And}, {"or", TokenKind::Or},
            {"true", TokenKind::Boolean}, {"false", TokenKind::Boolean},
        };
        for (const auto& [source, kind] : cases) check_single(source, kind, source);
    }

    SECTION("words that merely contain or resemble a keyword are identifiers") {
        for (const char* source : {"locals", "_local", "local1", "Local", "iff", "x_1", "_", "True"}) {
            check_single(source, TokenKind::Identifier, source);
        }
    }

    SECTION("a keyword ends at the first non-identifier character") {
        check_kinds("if(x)", {TokenKind::If, TokenKind::LParen, TokenKind::Identifier, TokenKind::RParen});
    }
}

TEST_CASE("Operators and punctuation", "[lexer]") {
    SECTION("each one lexes alone") {
        const Case cases[] = {
            {"=", TokenKind::Assign}, {"==", TokenKind::Equal}, {"!==", TokenKind::NotEqual},
            {"!", TokenKind::Not},
            {"+", TokenKind::Plus}, {"-", TokenKind::Minus}, {"*", TokenKind::Multiply},
            {"/", TokenKind::Divide}, {"^", TokenKind::Power}, {"%", TokenKind::Modulo},
            {">", TokenKind::GreaterThan}, {"<", TokenKind::LessThan},
            {">=", TokenKind::GreaterThanEqual}, {"<=", TokenKind::LessThanEqual},
            {"+=", TokenKind::PlusAssign}, {"-=", TokenKind::MinusAssign},
            {"*=", TokenKind::MultiplyAssign}, {"/=", TokenKind::DivideAssign},
            {"^=", TokenKind::PowerAssign}, {"%=", TokenKind::ModuloAssign},
            {"->", TokenKind::Arrow}, {"<-", TokenKind::BackArrow},
            {"++", TokenKind::Increment}, {"--", TokenKind::Decrement},
            {"#", TokenKind::Hashtag}, {"$", TokenKind::Dollar},
            {",", TokenKind::Comma}, {".", TokenKind::Period}, {"...", TokenKind::Ellipsis},
            {"(", TokenKind::LParen}, {")", TokenKind::RParen},
            {"[", TokenKind::LBracket}, {"]", TokenKind::RBracket},
            {"{", TokenKind::LBrace}, {"}", TokenKind::RBrace},
        };
        for (const auto& [source, kind] : cases) check_single(source, kind, source);
    }

    SECTION("longest match wins") {
        check_kinds("a!==b", {TokenKind::Identifier, TokenKind::NotEqual, TokenKind::Identifier});
        check_kinds("a<-b", {TokenKind::Identifier, TokenKind::BackArrow, TokenKind::Identifier});
        check_kinds("a->b", {TokenKind::Identifier, TokenKind::Arrow, TokenKind::Identifier});
        check_kinds("---", {TokenKind::Decrement, TokenKind::Minus});
    }

    SECTION("combinations ADAN has no token for split into smaller ones") {
        check_kinds("!=", {TokenKind::Not, TokenKind::Assign});
        check_kinds("<>", {TokenKind::LessThan, TokenKind::GreaterThan});
    }

    SECTION("minus is always Minus, never Negate (the parser decides)") {
        check_kinds("-x", {TokenKind::Minus, TokenKind::Identifier});
        check_kinds("a - -b", {TokenKind::Identifier, TokenKind::Minus, TokenKind::Minus, TokenKind::Identifier});
    }

    SECTION("whitespace is optional") {
        check_kinds("a+b", {TokenKind::Identifier, TokenKind::Plus, TokenKind::Identifier});
        check_kinds("a  +\t\nb", {TokenKind::Identifier, TokenKind::Plus, TokenKind::Identifier});
    }
}

TEST_CASE("Numbers", "[lexer]") {
    SECTION("integers and floats") {
        check_single("0", TokenKind::Int, "0");
        check_single("42", TokenKind::Int, "42");
        check_single("1.5", TokenKind::Float, "1.5");
        check_single("0.25", TokenKind::Float, "0.25");
    }

    SECTION("a dot needs a digit after it to be part of the number") {
        check_kinds("1.", {TokenKind::Int, TokenKind::Period});
        check_kinds("1...5", {TokenKind::Int, TokenKind::Ellipsis, TokenKind::Int});
        check_kinds("a.b", {TokenKind::Identifier, TokenKind::Period, TokenKind::Identifier});
    }

    SECTION("a negative number is Minus then Int") {
        check_kinds("-3", {TokenKind::Minus, TokenKind::Int});
    }
}

TEST_CASE("Strings", "[lexer]") {
    SECTION("both quote styles give String with the quotes removed") {
        check_single("\"hello\"", TokenKind::String, "hello");
        check_single("'world!'", TokenKind::String, "world!");
        check_single("\"\"", TokenKind::String, "");
    }

    SECTION("the other quote kind is ordinary text") {
        check_single("\"it's\"", TokenKind::String, "it's");
        check_single("'say \"hi\"'", TokenKind::String, "say \"hi\"");
    }

    SECTION("escapes are resolved") {
        check_single(R"("a\nb")", TokenKind::String, "a\nb");
        check_single(R"("a\tb")", TokenKind::String, "a\tb");
        check_single(R"("say \"hi\"")", TokenKind::String, "say \"hi\"");
        check_single(R"('it\'s')", TokenKind::String, "it's");
        check_single(R"("back\\slash")", TokenKind::String, "back\\slash");
    }

    SECTION("comment and operator characters inside a string are just text") {
        check_single("\"; not -- a comment\"", TokenKind::String, "; not -- a comment");
        check_single("\"${x}\"", TokenKind::String, "${x}");
    }

    SECTION("unterminated string is an Error holding what was read") {
        check_single("\"abc", TokenKind::Error, "\"abc");
    }

    SECTION("strings cannot span lines, and lexing resumes on the next line") {
        const auto tokens = lex_all("\"abc\nx");
        REQUIRE(tokens.size() == 2);
        CHECK(tokens[0].kind == TokenKind::Error);
        CHECK(tokens[1].kind == TokenKind::Identifier);
        CHECK(tokens[1].line == 2);
    }
}

TEST_CASE("Comments", "[lexer]") {
    SECTION("a line comment runs to the end of the line") {
        check_kinds("a ; ignored + stuff\nb", {TokenKind::Identifier, TokenKind::Identifier});
        check_kinds("; only a comment", {});
    }

    SECTION("a space after ; keeps it a line comment") {
        check_kinds("; -- still a line comment\nx", {TokenKind::Identifier});
    }

    SECTION("a block comment can span lines") {
        check_kinds("a ;-- one\ntwo\nthree --; b", {TokenKind::Identifier, TokenKind::Identifier});
        check_kinds(";----;", {});
    }

    SECTION("-- inside a block comment does not close it unless followed by ;") {
        check_kinds(";-- a -- b - c --; x", {TokenKind::Identifier});
        check_kinds(";-- a ---; x", {TokenKind::Identifier});
    }

    SECTION("--; outside a comment is Decrement then a line comment") {
        check_kinds("x--; trailing", {TokenKind::Identifier, TokenKind::Decrement});
    }

    SECTION("an unterminated block comment is an Error") {
        check_single(";-- never closed", TokenKind::Error, ";--");
        check_single(";--;", TokenKind::Error, ";--");
    }

    SECTION("code after a comment keeps correct positions") {
        const auto tokens = lex_all(";-- two\nlines --;\n  x");
        REQUIRE(tokens.size() == 1);
        CHECK(tokens[0].line == 3);
        CHECK(tokens[0].column == 3);
    }
}

TEST_CASE("Template strings", "[lexer]") {
    using enum TokenKind;

    SECTION("plain text") {
        check_kinds("`hello`", {Tick, TemplateString, Tick});
        const auto tokens = lex_all("`hello`");
        CHECK(tokens[1].lexeme == "hello");
    }

    SECTION("empty template") {
        check_kinds("``", {Tick, Tick});
    }

    SECTION("one interpolation") {
        check_kinds("`hi ${x}!`",
                    {Tick, TemplateString, InterpolateStart, Identifier, InterpolateEnd, TemplateString, Tick});
        const auto tokens = lex_all("`hi ${x}!`");
        CHECK(tokens[1].lexeme == "hi ");
        CHECK(tokens[3].lexeme == "x");
        CHECK(tokens[5].lexeme == "!");
    }

    SECTION("empty text segments produce no TemplateString") {
        check_kinds("`${x}`", {Tick, InterpolateStart, Identifier, InterpolateEnd, Tick});
        check_kinds("`${a}${b}`",
                    {Tick, InterpolateStart, Identifier, InterpolateEnd,
                     InterpolateStart, Identifier, InterpolateEnd, Tick});
    }

    SECTION("braces inside an interpolation do not end it early") {
        check_kinds("`a${ f <- ({1}) }b`",
                    {Tick, TemplateString, InterpolateStart, Identifier, BackArrow, LParen, LBrace, Int, RBrace,
                     RParen, InterpolateEnd, TemplateString, Tick});
    }

    SECTION("templates nest inside interpolations") {
        check_kinds("`a${`b${x}`}`",
                    {Tick, TemplateString, InterpolateStart,
                     Tick, TemplateString, InterpolateStart, Identifier, InterpolateEnd, Tick,
                     InterpolateEnd, Tick});
    }

    SECTION("code after a template lexes normally") {
        check_kinds("`a${x}` + 1", {Tick, TemplateString, InterpolateStart, Identifier, InterpolateEnd, Tick, Plus, Int});
    }

    SECTION("a lone } outside any interpolation is an ordinary RBrace") {
        check_kinds("}", {RBrace});
        check_kinds("`a` }", {Tick, TemplateString, Tick, RBrace});
    }

    SECTION("escapes and multi-line text") {
        auto tokens = lex_all(R"(`a\`b`)");
        REQUIRE(tokens.size() == 3);
        CHECK(tokens[1].lexeme == "a`b");

        tokens = lex_all(R"(`\${x}`)");
        REQUIRE(tokens.size() == 3);
        CHECK(tokens[1].kind == TemplateString);
        CHECK(tokens[1].lexeme == "${x}");

        tokens = lex_all("`line1\nline2` x");
        REQUIRE(tokens.size() == 4);
        CHECK(tokens[1].lexeme == "line1\nline2");
        CHECK(tokens[3].line == 2);
    }

    SECTION("unterminated template ends in an Error, then lexing finishes") {
        check_kinds("`abc", {Tick, TemplateString, Error});
        check_kinds("`", {Tick, Error});
    }
}

TEST_CASE("Errors and recovery", "[lexer]") {
    SECTION("a bad character is one Error token holding that character") {
        check_single("@", TokenKind::Error, "@");
        check_single("~", TokenKind::Error, "~");
        check_single("\\", TokenKind::Error, "\\");
    }

    SECTION("lexing continues after an error") {
        check_kinds("a @ b", {TokenKind::Identifier, TokenKind::Error, TokenKind::Identifier});
        check_kinds("@@", {TokenKind::Error, TokenKind::Error});
        check_kinds("1 ~ 2", {TokenKind::Int, TokenKind::Error, TokenKind::Int});
    }

    SECTION("a multi-byte UTF-8 character is a single Error") {
        check_single("\xC3\xA9", TokenKind::Error, "\xC3\xA9");               // é (2 bytes)
        check_single("\xE2\x82\xAC", TokenKind::Error, "\xE2\x82\xAC");       // € (3 bytes)
        check_single("\xF0\x9F\x98\x80", TokenKind::Error, "\xF0\x9F\x98\x80"); // emoji (4 bytes)
        check_kinds("a \xC3\xA9 b", {TokenKind::Identifier, TokenKind::Error, TokenKind::Identifier});
    }

    SECTION("UTF-8 inside strings, templates and comments is fine") {
        check_single("\"caf\xC3\xA9\"", TokenKind::String, "caf\xC3\xA9");
        check_kinds("; caf\xC3\xA9\nx", {TokenKind::Identifier});
    }

    SECTION("every kind of unterminated input still reaches Eof") {
        for (const char* source : {"\"abc", "'abc", "`abc", "`a${x", ";--", "`${`", "\"\\"}) {
            INFO("source: " << source);
            CHECK_NOTHROW(lex_all(source));
        }
    }
}

TEST_CASE("Lookahead", "[lexer]") {
    SECTION("peek does not consume") {
        Lexer lexer{"a b"};
        CHECK(lexer.peek().kind == TokenKind::Identifier);
        CHECK(lexer.peek().lexeme == "a");
        CHECK(lexer.peek().lexeme == "a");
        CHECK(lexer.next().lexeme == "a");
        CHECK(lexer.next().lexeme == "b");
    }

    SECTION("next after peek returns the peeked token, with its position") {
        Lexer lexer{"  x"};
        const Token peeked = lexer.peek();
        const Token taken = lexer.next();
        CHECK(taken.kind == peeked.kind);
        CHECK(taken.lexeme == peeked.lexeme);
        CHECK(taken.line == peeked.line);
        CHECK(taken.column == peeked.column);
        CHECK(taken.column == 3);
    }

    SECTION("peek and next can be interleaved") {
        Lexer lexer{"a b c"};
        CHECK(lexer.next().lexeme == "a");
        CHECK(lexer.peek().lexeme == "b");
        CHECK(lexer.next().lexeme == "b");
        CHECK(lexer.next().lexeme == "c");
        CHECK(lexer.peek().kind == TokenKind::Eof);
    }

    SECTION("peeking an Error does not lose it") {
        Lexer lexer{"@ a"};
        CHECK(lexer.peek().kind == TokenKind::Error);
        CHECK(lexer.next().kind == TokenKind::Error);
        CHECK(lexer.next().kind == TokenKind::Identifier);
    }

    SECTION("Eof repeats forever, from next and peek") {
        Lexer lexer{"x"};
        CHECK(lexer.next().kind == TokenKind::Identifier);
        for (int i = 0; i < 3; ++i) {
            CHECK(lexer.peek().kind == TokenKind::Eof);
            CHECK(lexer.next().kind == TokenKind::Eof);
        }
    }

    SECTION("empty and whitespace-only input is just Eof") {
        for (const char* source : {"", "   ", "\n\t\r\n"}) {
            Lexer lexer{source};
            CHECK(lexer.next().kind == TokenKind::Eof);
        }
    }
}

TEST_CASE("Line and column positions", "[lexer]") {
    SECTION("1-based, across lines") {
        const auto tokens = lex_all("a\n  bb\nccc");
        REQUIRE(tokens.size() == 3);
        CHECK((tokens[0].line == 1 && tokens[0].column == 1));
        CHECK((tokens[1].line == 2 && tokens[1].column == 3));
        CHECK((tokens[2].line == 3 && tokens[2].column == 1));
    }

    SECTION("a token's position is where it starts") {
        const auto tokens = lex_all("local x <- 12");
        REQUIRE(tokens.size() == 4);
        CHECK(tokens[0].column == 1);
        CHECK(tokens[1].column == 7);
        CHECK(tokens[2].column == 9);
        CHECK(tokens[3].column == 12);
    }

    SECTION("Eof position follows the last line") {
        Lexer lexer{"a\n"};
        lexer.next();
        const Token eof = lexer.next();
        CHECK(eof.kind == TokenKind::Eof);
        CHECK(eof.line == 2);
        CHECK(eof.column == 1);
    }
}

#ifdef ADAN_QUICK_REFERENCE
TEST_CASE("quick-reference.adn lexes without errors", "[lexer][integration]") {
    std::ifstream file{ADAN_QUICK_REFERENCE};
    REQUIRE(file.is_open());
    std::stringstream buffer;
    buffer << file.rdbuf();

    const auto tokens = lex_all(buffer.str());
    REQUIRE_FALSE(tokens.empty());
    for (const Token& token : tokens) {
        INFO("unexpected Error token \"" << token.lexeme << "\" at " << token.line << ":" << token.column);
        CHECK(token.kind != TokenKind::Error);
    }

    // The file ends with: print <- ("...")
    REQUIRE(tokens.size() >= 5);
    CHECK(tokens[0].kind == TokenKind::Identifier);
    CHECK(tokens[1].kind == TokenKind::BackArrow);
    CHECK(tokens[2].kind == TokenKind::LParen);
    CHECK(tokens[3].kind == TokenKind::String);
    CHECK(tokens[4].kind == TokenKind::RParen);
}
#endif
