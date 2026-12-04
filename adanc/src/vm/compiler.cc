#include "compiler.hh"
#include "ast.hh"
#include "ast-helpers.hh"
#include "chunk.hh"
#include "emit.hh"

#include <format>
#include <memory>

Chunk Compiler::compile(const std::vector<std::unique_ptr<Stmt>>& stmts)
{
    for (const auto& stmt : stmts)
        compile_stmt(stmt.get());
    return chunk;
}

void Compiler::compile_expr(const Expr* expr)
{
    if (auto* literal = dynamic_cast<const IntLiteral*>(expr))
    {
        const auto index = emit_constant(literal->value);
        emit(Opcode::Push);
        emit(index);
    }
    else if (auto* variable = dynamic_cast<const Identifier*>(expr))
    {
        const auto index = emit_symbol(variable->name);
        emit(Opcode::Load);
        emit(index);
    }
    else if (auto* binary_expr = dynamic_cast<const BinaryExpr*>(expr))
    {
        if (binary_expr->op == BinaryOp::Equal)
        {
            const auto* target = dynamic_cast<const Identifier*>(binary_expr->lhs.get());
            if (target == nullptr)
                diagnostics.error(std::format("Assignment target must be a variable"));

            const auto local = symbols.find(target->name);
            if (local == symbols.end())
                diagnostics.error(std::format("Variable: \"{}\" does not exist", target->name));

            compile_expr(binary_expr->rhs.get());
            emit(Opcode::Store);
            emit(local->second);
        }

        compile_expr(binary_expr->lhs.get());
        compile_expr(binary_expr->rhs.get());

        switch (binary_expr->op)
        {
        case BinaryOp::Plus:
            emit(Opcode::Plus);
            break;
        case BinaryOp::Minus:
            emit(Opcode::Minus);
            break;
        case BinaryOp::Multiply:
            emit(Opcode::Multiply);
            break;
        case BinaryOp::Divide:
            emit(Opcode::Divide);
            break;
        case BinaryOp::Equal:
            break;
        default:
            diagnostics.error(std::format("Unsupported binary operator: \"{}\"", op_to_string(binary_expr->op)));
        }
    }
    else if (auto* unary_expr = dynamic_cast<const UnaryExpr*>(expr))
    {
        compile_expr(unary_expr->operand.get());

        switch (unary_expr->op)
        {
        case UnaryOp::Minus:
            emit(Opcode::Negate);
            break;
        default:
            diagnostics.error(std::format("Unsupported unary operator: \"{}\"", op_to_string(unary_expr->op)));
        }
    }
}

void Compiler::compile_stmt(const Stmt* stmt)
{
    if (auto* local = dynamic_cast<const LocalDecl*>(stmt))
    {
        compile_expr(local->init.get());
        const auto index = emit_symbol(local->name);
        emit(Opcode::Store);
        emit(index);
    }

    if (auto* expr = dynamic_cast<const ExprStmt*>(stmt))
    {
        compile_expr(expr->expr.get());
    }
}