#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <memory_resource>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

#include "tokens.h"

struct Position {
    std::size_t line{}, column{};
};

// Expressions

enum class ExprClass : std::uint8_t {
    Integer, Float, String, Name, Boolean, Unary, Binary, Call,
};

struct Expr {
    ExprClass expr_class;
    Position position;
};

template <ExprClass Class>
struct ExprBase : Expr {
    ExprBase(const Position position) : Expr{Class, position} {}
};

struct IntegerExpr : ExprBase<ExprClass::Integer> {
    std::int64_t value;
};

struct FloatExpr : ExprBase<ExprClass::Float> {
    double value;
};

struct StringExpr : ExprBase<ExprClass::String> {
    std::string_view value;
};

struct NameExpr : ExprBase<ExprClass::Name> {
    std::string_view name;
};

struct BooleanExpr : ExprBase<ExprClass::Boolean> {
    bool value;
};

struct UnaryExpr : ExprBase<ExprClass::Unary> {
    TokenClass op;
    Expr* operand;
};

struct BinaryExpr : ExprBase<ExprClass::Binary> {
    Expr* left;
    TokenClass op;
    Expr* right;
};

struct CallExpr : ExprBase<ExprClass::Call> {
    Expr* callee;
    std::span<Expr*> arguments;
};

// Statements

enum class StmtClass : std::uint8_t {
    Expression, Block, Local, Assign, If, While, ForRange, ForIn, Function, Return,
};

struct Stmt {
    StmtClass stmt_class;
    Position position;
};

template <StmtClass Class>
struct StmtBase : Stmt {
    StmtBase(const Position position) : Stmt{Class, position} {}
};

struct ExprStmt : StmtBase<StmtClass::Expression> {
    Expr* expression;
};

struct BlockStmt : StmtBase<StmtClass::Block> {
    std::span<Stmt*> statements;
};

struct LocalStmt : StmtBase<StmtClass::Local> {
    std::string_view name;
    Expr* initializer;
};

struct AssignStmt : StmtBase<StmtClass::Assign> {
    std::string_view target;
    TokenClass op;
    Expr* value;
};

struct IfStmt : StmtBase<StmtClass::If> {
    Expr* condition;
    BlockStmt* body;
    Stmt* otherwise{};
};

struct WhileStmt : StmtBase<StmtClass::While> {
    Expr* condition;
    BlockStmt* body;
};

struct ForRangeStmt : StmtBase<StmtClass::ForRange> {
    std::string_view variable;
    Expr* start;
    Expr* end;
    Expr* step;
    BlockStmt* body;
};

struct ForInStmt : StmtBase<StmtClass::ForIn> {
    std::string_view variable;
    Expr* iterable;
    BlockStmt* body;
};

struct FunctionStmt : StmtBase<StmtClass::Function> {
    std::string_view name;
    std::span<std::string_view> parameters;
    BlockStmt* body;
};

struct ReturnStmt : StmtBase<StmtClass::Return> {
    Expr* value;
};

// Arena

struct AstArena {

    /*  std::pmr::monotonic_buffer_resource itself cannot be moved, wrapping
        it inside of a std::unique_ptr lets us return an Ast from the parser
        without moving or invalidating any of the node pointers inside of it  */

    std::unique_ptr<std::pmr::monotonic_buffer_resource> resource = std::make_unique<std::pmr::monotonic_buffer_resource>();

    template <typename T, typename...Args>
    T* make(Args&&... args) {
        static_assert(std::is_trivially_destructible_v<T>);             /*  Since the arena never calls destructors, this will stop us at
                                                                            compile time if a std::string or std::vector member is added to a node  */
        
        void* memory = resource->allocate(sizeof(T), alignof(T));
        return ::new (memory) T(std::forward<Args>(args)...);
    }

    template <typename T>
    std::span<T> copy_span(std::span<const T> items) {
        static_assert(std::is_trivially_copyable_v<T>);
        if (items.empty()) {
            return {};
        }

        void* memory = resource->allocate(items.size_bytes(), alignof(T));
        std::memcpy(memory, items.data(), items.size_bytes());
        return {static_cast<T*>(memory), items.size()};
    }

    std::string_view copy_string(std::string_view text) {
        if (text.empty()) {
            return {};
        }

        void* memory = resource->allocate(text.size(), alignof(char));
        std::memcpy(memory, text.data(), text.size());
        return {static_cast<const char*>(memory), text.size()};
    }
};

struct Ast {
    AstArena arena;
    std::span<Stmt*> statements;
};