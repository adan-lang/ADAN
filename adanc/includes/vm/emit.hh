#pragma once

#include "vm.hh"

inline void VM::emit(const std::uint8_t value)
{
    chunk.bytecode.emplace_back(value);
}

inline void VM::emit(const Opcode value)
{
    chunk.bytecode.emplace_back(static_cast<std::uint8_t>(value));
}

inline std::uint8_t VM::emit_constant(const std::int64_t constant)
{
    const auto index = static_cast<std::uint8_t>(chunk.constants.size());
    chunk.constants.emplace_back(constant);
    return index;
}