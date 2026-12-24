//
// Created by lily on 12/23/26.
//

#pragma once

#include <cstdint>
#include <format>
#include <string>

#include "tools.hh"

enum TokenKind : std::uint8_t {
    Identifier, /* ^[A-Za-z_][A-Za-z0-9_]*$ */
    Eof,
    Error /* Bad input; lexeme holds the offending text */,

    // Binary Operators
    Assign /* = */, Equal /* == */,
    NotEqual /* !== */,

    Plus, Minus, Multiply, Divide, Power, Modulo,
    GreaterThan, LessThan, GreaterThanEqual, LessThanEqual,

    PlusAssign /* += */, MinusAssign, MultiplyAssign, DivideAssign, PowerAssign, ModuloAssign,

    Arrow /* -> */, BackArrow /* <- */,

    // Unary Operators
    Negate,
    Hashtag,
    Increment, Decrement,
    Not /* ! */,
    Dollar,

    // Keywords
    Local, Function,
    For, In,
    While,
    If,
    And, Or,

    // Generic
    Comma, Period,
    Quote, Apostrophe, Tick,
    Ellipsis,

    LBrace, RBrace,
    LBracket, RBracket,
    LParen, RParen,

    // Literals
    Int,
    Float,
    String,
    Boolean,
    TemplateString /* Raw string segment */,
    InterpolateStart /* ${ */, InterpolateEnd /* } */,
};

struct Token {
    TokenKind kind;
    std::string lexeme;

    int line{};
    int column{};
};