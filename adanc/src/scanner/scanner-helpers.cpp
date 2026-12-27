#include "scanner-helpers.h"

#include <string_view>

#include "tokens.h"

std::string_view token_class_name(const TokenClass token_class) {
    switch (token_class) {
        case TokenClass::Identifier:
            return "Identifier";
        case TokenClass::Eof:
            return "Eof";

        /* Literals */
        case TokenClass::Integer:
            return "Integer";
        case TokenClass::Float:
            return "Float";
        case TokenClass::String:
            return "String";
        case TokenClass::Boolean:
            return "Boolean";

        /* Symbols */
        case TokenClass::Plus:
            return "Plus";
        case TokenClass::Minus:
            return "Minus";
        case TokenClass::Multiply:
            return "Multiply";
        case TokenClass::Divide:
            return "Divide";
        case TokenClass::PlusAS:
            return "PlusAS";
        case TokenClass::MinusAS:
            return "MinusAS";
        case TokenClass::MultiplyAS:
            return "MultiplyAS";
        case TokenClass::DivideAS:
            return "DivideAS";
        case TokenClass::Increment:
            return "Increment";
        case TokenClass::Decrement:
            return "Decrement";
        case TokenClass::Greater:
            return "Greater";
        case TokenClass::Less:
            return "Less";
        case TokenClass::GreaterEQ:
            return "GreaterEQ";
        case TokenClass::LessEQ:
            return "LessEQ";
        case TokenClass::Assign:
            return "Assign";
        case TokenClass::Equal:
            return "Equal";
        case TokenClass::LParen:
            return "LParen";
        case TokenClass::RParen:
            return "RParen";
        case TokenClass::LBrace:
            return "LBrace";
        case TokenClass::RBrace:
            return "RBrace";
        case TokenClass::Quote:
            return "Quote";
        case TokenClass::Apostrophe:
            return "Apostrophe";
        case TokenClass::Comma:
            return "Comma";
        case TokenClass::Arrow:
            return "Arrow";
        case TokenClass::BackArrow:
            return "BackArrow";

        /* Keywords */
        case TokenClass::Local:
            return "Local";
        case TokenClass::Function:
            return "Function";
        case TokenClass::If:
            return "If";
        case TokenClass::While:
            return "While";
        case TokenClass::For:
            return "For";
        case TokenClass::And:
            return "And";
        case TokenClass::Or:
            return "Or";
        case TokenClass::Not:
            return "Not";
        case TokenClass::In:
            return "In";

        default:
            return "Unknown";
    }
}