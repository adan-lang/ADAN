#pragma once

#include <cstdint>

enum class Opcode : std::uint8_t // Each opcode is a byte
{
    Push,
    Load,
    Store,
    Plus,
    Minus,
    Multiply,
    Divide,
    Negate,
};