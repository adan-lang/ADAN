//
// Created by lily on 12/23/26.
//

#pragma once

#include <string>

#include "tokens.hh"

inline std::string get_token_name(const TokenKind kind) {
    switch (kind) {
        case TokenKind::Identifier:
            return "Identifier";
        case TokenKind::Eof:
            return "Eof";
        case TokenKind::Error:
            return "Error";

        case TokenKind::Assign:
            return "Assign";
        case TokenKind::Equal:
            return "Equal";
        case TokenKind::NotEqual:
            return "NotEqual";

        case TokenKind::Plus:
            return "Plus";
        case TokenKind::Minus:
            return "Minus";
        case TokenKind::Multiply:
            return "Multiply";
        case TokenKind::Divide:
            return "Divide";
        case TokenKind::Power:
            return "Power";
        case TokenKind::Modulo:
            return "Modulo";
        case TokenKind::GreaterThan:
            return "GreaterThan";
        case TokenKind::LessThan:
            return "LessThan";
        case TokenKind::GreaterThanEqual:
            return "GreaterThanEqual";
        case TokenKind::LessThanEqual:
            return "LessThanEqual";
        case TokenKind::PlusAssign:
            return "PlusAssign";
        case TokenKind::MinusAssign:
            return "MinusAssign";
        case TokenKind::MultiplyAssign:
            return "MultiplyAssign";
        case TokenKind::DivideAssign:
            return "DivideAssign";
        case TokenKind::PowerAssign:
            return "PowerAssign";
        case TokenKind::ModuloAssign:
            return "ModuloAssign";

        case TokenKind::Arrow:
            return "Arrow";
        case TokenKind::BackArrow:
            return "BackArrow";

        case TokenKind::Negate:
            return "Negate";
        case TokenKind::Hashtag:
            return "Hashtag";
        case TokenKind::Increment:
            return "Increment";
        case TokenKind::Decrement:
            return "Decrement";
        case TokenKind::Not:
            return "Not";
        case TokenKind::Dollar:
            return "Dollar";

        case TokenKind::Local:
            return "Local";
        case TokenKind::Function:
            return "Function";
        case TokenKind::For:
            return "For";
        case TokenKind::In:
            return "In";
        case TokenKind::While:
            return "While";
        case TokenKind::If:
            return "If";
        case TokenKind::And:
            return "And";
        case TokenKind::Or:
            return "Or";

        case TokenKind::Comma:
            return "Comma";
        case TokenKind::Period:
            return "Period";
        case TokenKind::Quote:
            return "Quote";
        case TokenKind::Apostrophe:
            return "Apostrophe";
        case TokenKind::Tick:
            return "Tick";
        case TokenKind::Ellipsis:
            return "Ellipsis";

        case TokenKind::LBrace:
            return "LBrace";
        case TokenKind::RBrace:
            return "RBrace";
        case TokenKind::LBracket:
            return "LBracket";
        case TokenKind::RBracket:
            return "RBracket";
        case TokenKind::LParen:
            return "LParen";
        case TokenKind::RParen:
            return "RParen";

        case TokenKind::Int:
            return "Int";
        case TokenKind::Float:
            return "Float";
        case TokenKind::String:
            return "String";
        case TokenKind::Boolean:
            return "Boolean";
        case TokenKind::TemplateString:
            return "TemplateString";
        case TokenKind::InterpolateStart:
            return "InterpolateStart";
        case TokenKind::InterpolateEnd:
            return "InterpolateEnd";

        default:
            return "Unknown";
    }
}