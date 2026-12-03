#pragma once

#include "chunk.hh"

#include <vector>
#include <cstdint>
#include <print>

#include "opcode.hh"

/**
 *
 * @def A chunk is a structure that owns the instruction stream and constants pool.
 */
struct Chunk
{
    std::vector<std::uint8_t> bytecode;
    std::vector<std::int64_t> constants;
};

inline void dump_chunk(const Chunk& chunk)
{
    for (std::size_t i = 0; i < chunk.bytecode.size(); ++i)
    {
        switch (static_cast<Opcode>(chunk.bytecode[i]))
        {
        case Opcode::Push:
            {
                const auto index = chunk.bytecode[++i];
                std::println(R"({:04d} | Push: "{}" at Index: "{}")", i - 1, index, chunk.constants[index]);
                break;
            }
        case Opcode::Load:
            std::println("{:04d} | Load:  \"[{}]\"", i, chunk.bytecode[++i]);
            break;
        case Opcode::Store:
            std::println("{:04d} | Store: \"[{}]\"", i, chunk.bytecode[++i]);
            break;
        case Opcode::Plus:
            std::println("{:04d} | Plus", i);
            break;
        case Opcode::Minus:
            std::println("{:04d} | Minus", i);
            break;
        case Opcode::Multiply:
            std::println("{:04d} | Multiply", i);
            break;
        case Opcode::Divide:
            std::println("{:04d} | Divide", i);
            break;
        case Opcode::Negate:
            std::println("{:04d} | Negate", i);
            break;
        }
    }
}