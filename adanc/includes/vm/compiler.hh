#pragma once

#include "chunk.hh"
#include "ast.hh"
#include "diagnostics.hh"

#include <string>
#include <unordered_map>
#include <memory>

#include "opcode.hh"

class Compiler
{
public:
    explicit Compiler(Diagnostics& diagnostics) : diagnostics{diagnostics}
    {
    }

    Chunk compile(const std::vector<std::unique_ptr<Stmt>>& stmts);

private:
    Diagnostics& diagnostics;
    std::unordered_map<std::string, std::uint8_t> symbols;
    Chunk chunk;

    void compile_expr(const Expr* expr);
    void compile_stmt(const Stmt* stmt);

    // Helpers

    void emit(std::uint8_t value);
    void emit(Opcode value);

    std::uint8_t emit_symbol(const std::string& symbol);
    std::uint8_t emit_constant(std::int64_t constant);
};