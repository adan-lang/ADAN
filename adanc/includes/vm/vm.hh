#pragma once

#include <cstddef>
#include <cstdint>
#include <format>
#include <limits>
#include <optional>
#include <string_view>
#include <vector>

#include "chunk.hh"
#include "diagnostics.hh"

class VM
{
public:
    explicit VM(Diagnostics& diagnostics) : diagnostics{diagnostics}
    {
    }

    std::optional<std::int64_t> run(Chunk& chunk_to_run) // Execute a specific chunk
    {
        chunk = &chunk_to_run;
        ip = 0;

        while (ip < chunk->bytecode.size())
        {
            switch (static_cast<Opcode>(chunk->bytecode[ip++]))
            {
            case Opcode::Push:
                {
                    const auto index = read_byte("constant index");
                    if (index >= chunk->constants.size())
                        diagnostics.error(std::format("Invalid constant index in bytecode: {}", index));
                    push(chunk->constants[index]);
                    break;
                }
            case Opcode::Load:
                load(read_byte("variable index"));
                break;
            case Opcode::Store:
                store(read_byte("variable index"));
                break;
            case Opcode::Plus:
                {
                    require_stack(2, "addition");
                    const auto rhs = pop();
                    const auto lhs = pop();
                    push(lhs + rhs);
                    break;
                }
            case Opcode::Minus:
                {
                    require_stack(2, "subtraction");
                    const auto rhs = pop();
                    const auto lhs = pop();
                    push(lhs - rhs);
                    break;
                }
            case Opcode::Multiply:
                {
                    require_stack(2, "multiplication");
                    const auto rhs = pop();
                    const auto lhs = pop();
                    push(lhs * rhs);
                    break;
                }
            case Opcode::Divide:
                {
                    require_stack(2, "division");
                    const auto rhs = pop();
                    const auto lhs = pop();
                    if (rhs == 0)
                        diagnostics.error("Division by zero");
                    if (lhs == std::numeric_limits<std::int64_t>::min() && rhs == -1)
                        diagnostics.error("Integer overflow during division");
                    push(lhs / rhs);
                    break;
                }
            case Opcode::Negate:
                {
                    require_stack(1, "negation");
                    const auto value = pop();
                    if (value == std::numeric_limits<std::int64_t>::min())
                        diagnostics.error("Integer overflow during negation");
                    push(-value);
                    break;
                }
            default:
                diagnostics.error(std::format("Attempted to run unsupported opcode: \"{}\"",
                                              static_cast<unsigned int>(chunk->bytecode[ip - 1])));
            }
        }

        if (values.empty())
            return std::nullopt;
        return values.back();
    }

private:
    Diagnostics& diagnostics;
    std::vector<std::int64_t> values;
    std::vector<std::int64_t> variables;
    std::size_t ip{}; // Instruction Pointer
    Chunk* chunk{nullptr};

    std::uint8_t read_byte(const std::string_view operand_name)
    {
        if (ip >= chunk->bytecode.size())
            diagnostics.error(std::format("Unexpected end of bytecode while reading {}", operand_name));
        return chunk->bytecode[ip++];
    }

    void require_stack(const std::size_t count, const std::string_view operation) const
    {
        if (values.size() < count)
            diagnostics.error(std::format("VM stack underflow during {}: expected {} value(s), found {}",
                                          operation, count, values.size()));
    }

    void push(std::int64_t value)
    {
        values.emplace_back(value);
    }

    std::int64_t pop()
    {
        const auto value = values.back();
        values.pop_back();
        return value;
    }

    void load(const std::uint8_t index)
    {
        if (index >= variables.size())
            diagnostics.error(std::format("Read from uninitialized VM variable slot: {}", index));
        push(variables[index]);
    }

    void store(const std::uint8_t index)
    {
        require_stack(1, "store");
        if (variables.size() <= index)
            variables.resize(index + 1);
        variables[index] = pop();
    }
};