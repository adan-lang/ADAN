#pragma once

#include "operator-table.hh"

void register_binary_arithmetic(OperatorTable &table);
void register_binary_assignment(OperatorTable &table);
void register_binary_comparison(OperatorTable &table);
void register_binary_logical(OperatorTable &table);

void register_unary(OperatorTable &table);