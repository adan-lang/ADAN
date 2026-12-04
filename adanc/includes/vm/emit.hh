#pragma once

#include "compiler.hh"

inline void Compiler::emit(const std::uint8_t value)
{
    chunk.bytecode.emplace_back(value);
}

inline void Compiler::emit(const Opcode value)
{
    chunk.bytecode.emplace_back(static_cast<std::uint8_t>(value));
}

inline std::uint8_t Compiler::emit_constant(const std::int64_t constant)
{
    const auto index = static_cast<std::uint8_t>(chunk.constants.size());
    chunk.constants.emplace_back(constant);
    return index;
}

inline std::uint8_t Compiler::emit_symbol(const std::string& symbol)
{
    if (const auto it = symbols.find(symbol); it != symbols.end())
        return it->second;

    const auto index = static_cast<std::uint8_t>(symbols.size());
    symbols.emplace(symbol, index);
    return index;
}