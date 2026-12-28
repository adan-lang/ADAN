#include "ast.hh"
#include "operator-table.hh"
#include "types.hh"

[[maybe_unused]] void register_binary_logical(OperatorTable &table)
{
    {
        table.add_operator(BinaryOperator{make_bool(), BinaryOp::And, make_bool(), make_bool()});
        table.add_operator(BinaryOperator{make_bool(), BinaryOp::Or, make_bool(), make_bool()});
    }
}
