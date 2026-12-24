//
// Created by lily on 12/23/26.
//

#include "lexer/lexer.hh"

#include <string_view>
#include <unordered_map>
#include <utility>

namespace {
    bool is_digit(const char c) { return c >= '0' && c <= '9'; }

    bool is_ident_start(const char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }

    bool is_ident_part(const char c) { return is_ident_start(c) || is_digit(c); }

    // Maps the character after a backslash to the character it stands for.
    // Anything unrecognised (\\ \" \' \` \$ ...) just stands for itself.
    char unescape(const char c) {
        switch (c) {
            case 'n': return '\n';
            case 't': return '\t';
            case 'r': return '\r';
            case '0': return '\0';
            default: return c;
        }
    }

    const std::unordered_map<std::string_view, TokenKind> keywords = {
        {"local", Local}, {"function", Function},
        {"for", For}, {"in", In},
        {"while", While}, {"if", If},
        {"and", And}, {"or", Or},
        {"true", Boolean}, {"false", Boolean},
    };
}

Lexer::Lexer(std::string source) : src_(std::move(source)) {}

Token Lexer::next() {
    if (peeked_) {
        Token token = std::move(*peeked_);
        peeked_.reset();
        return token;
    }
    return scan();
}

const Token &Lexer::peek() {
    if (!peeked_) peeked_ = scan();
    return *peeked_;
}

bool Lexer::at_end() const { return pos_ >= src_.size(); }

char Lexer::cur(const std::size_t offset) const {
    return pos_ + offset < src_.size() ? src_[pos_ + offset] : '\0';
}

// Consumes one character, keeping line/column up to date.
char Lexer::advance() {
    if (at_end()) return '\0';
    const char c = src_[pos_++];
    if (c == '\n') {
        ++line_;
        column_ = 1;
    } else {
        ++column_;
    }
    return c;
}

// Consumes the next character only if it is `expected`.
bool Lexer::match(const char expected) {
    if (at_end() || src_[pos_] != expected) return false;
    advance();
    return true;
}

// Skips whitespace and comments. Returns an Error token only for an unterminated ";--" block.
std::optional<Token> Lexer::skip_trivia() {
    for (;;) {
        const char c = cur();
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            advance();
        } else if (c == ';') {
            const int line = line_, column = column_;
            if (cur(1) == '-' && cur(2) == '-') {
                // Block comment: ";--" ... "--;"
                advance(); advance(); advance();
                bool closed = false;
                while (!at_end()) {
                    if (cur() == '-' && cur(1) == '-' && cur(2) == ';') {
                        advance(); advance(); advance();
                        closed = true;
                        break;
                    }
                    advance();
                }
                if (!closed) return Token{Error, ";--", line, column};
            } else {
                // Line comment: ";" to end of line
                while (!at_end() && cur() != '\n') advance();
            }
        } else {
            return std::nullopt;
        }
    }
}

Token Lexer::scan() {
    if (contexts_.back().in_template) return scan_template();
    if (auto error = skip_trivia()) return *error;

    const int line = line_, column = column_;
    auto make = [&](const TokenKind kind, std::string lexeme) {
        return Token{kind, std::move(lexeme), line, column};
    };

    if (at_end()) return make(Eof, "");

    const char c = cur();

    if (is_ident_start(c)) {
        const std::size_t start = pos_;
        while (is_ident_part(cur())) advance();
        std::string text = src_.substr(start, pos_ - start);
        const auto keyword = keywords.find(text);
        return make(keyword != keywords.end() ? keyword->second : Identifier, std::move(text));
    }

    if (is_digit(c)) return scan_number(line, column);
    if (c == '"' || c == '\'') return scan_string(c, line, column);

    advance();
    switch (c) {
        case '+':
            if (match('+')) return make(Increment, "++");
            if (match('=')) return make(PlusAssign, "+=");
            return make(Plus, "+");
        case '-':
            if (match('-')) return make(Decrement, "--");
            if (match('=')) return make(MinusAssign, "-=");
            if (match('>')) return make(Arrow, "->");
            return make(Minus, "-"); // unary vs binary is the parser's call
        case '*':
            return match('=') ? make(MultiplyAssign, "*=") : make(Multiply, "*");
        case '/':
            return match('=') ? make(DivideAssign, "/=") : make(Divide, "/");
        case '^':
            return match('=') ? make(PowerAssign, "^=") : make(Power, "^");
        case '%':
            return match('=') ? make(ModuloAssign, "%=") : make(Modulo, "%");
        case '=':
            return match('=') ? make(Equal, "==") : make(Assign, "=");
        case '!':
            if (cur() == '=' && cur(1) == '=') {
                advance(); advance();
                return make(NotEqual, "!==");
            }
            return make(Not, "!");
        case '<':
            if (match('=')) return make(LessThanEqual, "<=");
            if (match('-')) return make(BackArrow, "<-");
            return make(LessThan, "<");
        case '>':
            return match('=') ? make(GreaterThanEqual, ">=") : make(GreaterThan, ">");
        case '#': return make(Hashtag, "#");
        case '$': return make(Dollar, "$");
        case ',': return make(Comma, ",");
        case '.':
            if (cur() == '.' && cur(1) == '.') {
                advance(); advance();
                return make(Ellipsis, "...");
            }
            return make(Period, ".");
        case '`':
            contexts_.push_back({true, 0});
            return make(Tick, "`");
        case '{':
            ++contexts_.back().depth;
            return make(LBrace, "{");
        case '}':
            if (contexts_.back().depth > 0) {
                --contexts_.back().depth;
                return make(RBrace, "}");
            }
            if (contexts_.size() > 1) {
                // This brace closes a "${" - go back to reading the template text.
                contexts_.pop_back();
                return make(InterpolateEnd, "}");
            }
            return make(RBrace, "}");
        case '[': return make(LBracket, "[");
        case ']': return make(RBracket, "]");
        case '(': return make(LParen, "(");
        case ')': return make(RParen, ")");
        default: {
            // Bad character. Swallow a whole UTF-8 sequence so one symbol gives one Error.
            std::string bad(1, c);
            if (static_cast<unsigned char>(c) >= 0xC0) {
                while ((static_cast<unsigned char>(cur()) & 0xC0) == 0x80) bad += advance();
            }
            return make(Error, std::move(bad));
        }
    }
}

// Int is digits; Float is digits '.' digits. A '.' not followed by a digit is left alone (Period / Ellipsis).
Token Lexer::scan_number(const int line, const int column) {
    const std::size_t start = pos_;
    while (is_digit(cur())) advance();

    bool is_float = false;
    if (cur() == '.' && is_digit(cur(1))) {
        is_float = true;
        advance();
        while (is_digit(cur())) advance();
    }
    return Token{is_float ? Float : Int, src_.substr(start, pos_ - start), line, column};
}

// "..." or '...'. The token's lexeme is the contents with quotes removed and escapes resolved.
// A string may not span lines; hitting a newline or EOF yields an Error holding what was read.
Token Lexer::scan_string(const char quote, const int line, const int column) {
    advance(); // opening quote
    std::string value;
    while (!at_end() && cur() != quote && cur() != '\n') {
        const char c = advance();
        if (c == '\\' && !at_end() && cur() != '\n') {
            value += unescape(advance());
        } else {
            value += c;
        }
    }
    if (cur() != quote) return Token{Error, std::string(1, quote) + value, line, column};
    advance(); // closing quote
    return Token{String, std::move(value), line, column};
}

// Called while inside `...`. Produces one of: closing Tick, "${", or a run of raw text.
Token Lexer::scan_template() {
    const int line = line_, column = column_;

    if (at_end()) {
        contexts_.pop_back(); // give up on the template so we don't report this forever
        return Token{Error, "`", line, column};
    }
    if (cur() == '`') {
        advance();
        contexts_.pop_back();
        return Token{Tick, "`", line, column};
    }
    if (cur() == '$' && cur(1) == '{') {
        advance(); advance();
        contexts_.push_back({false, 0});
        return Token{InterpolateStart, "${", line, column};
    }

    std::string text;
    while (!at_end() && cur() != '`' && !(cur() == '$' && cur(1) == '{')) {
        const char c = advance();
        if (c == '\\' && !at_end()) {
            text += unescape(advance());
        } else {
            text += c;
        }
    }
    return Token{TemplateString, std::move(text), line, column};
}
