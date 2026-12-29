#pragma once

#include <format>
#include <stdexcept>
#include <vector>

#include "ast.h"
#include "scanner-helpers.h"
#include "scanner.h"
#include "tokens.h"

class Parser {
    Lexer scanner;
    AstArena arena;
    Token current_token;
    Token next_token;

public:
    explicit Parser(
        const std::string_view source
    ): scanner{source}, current_token(), next_token() {} 

    Ast parse() {
        std::vector<Stmt*> statements;
        current_token = scanner.next();
        next_token = scanner.next();
        
        while (current_token.token_class != TokenClass::Eof) {
            statements.emplace_back(parse_stmt());
        }

        auto span = arena.copy_span<Stmt*>(statements);
        return Ast{std::move(arena), span};
    }

private:
    Token advance() {
        Token previous = std::move(current_token);             /*  std::move converts and lvalue into an xvalue, which tells the
                                                                   compiler the instance may be moved  */

        current_token = std::move(next_token);
        next_token = scanner.next();

        return previous;
    }

    Token expect_token_class(const TokenClass token_class) {
        if (current_token.token_class != token_class) {
            throw std::runtime_error(std::format("Expected class {}, but got {} ({})", token_class_name(token_class), token_class_name(current_token.token_class), current_token.lexeme));
        }

        return advance();
    }

    // Statements
    Stmt* parse_stmt();
    BlockStmt* parse_block();

    Stmt* parse_local();
    Stmt* parse_function();
    Stmt* parse_return();
    Stmt* parse_if();
    Stmt* parse_while();
    Stmt* parse_for();

    // Expressions
    Expr* parse_expr();
    Expr* parse_or();
    Expr* parse_and();
    Expr* parse_not();
    Expr* parse_comparison();
    Expr* parse_additive();
    Expr* parse_multiplicative();
    Expr* parse_unary();
    Expr* parse_power();
    Expr* parse_postfix();
    Expr* parse_primary();
};