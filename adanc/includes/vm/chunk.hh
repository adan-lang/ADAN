#pragma once

#include "chunk.hh"

#include <vector>
#include <cstdint>

/**
 *
 * @def A chunk is a structure that owns the instruction stream and constants pool.
 */
struct Chunk
{
    std::vector<std::uint8_t> bytecode;
    std::vector<std::int64_t> constants;
};