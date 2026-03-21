#pragma once

#include <cstdint>
#include <vector>
#include <list>

using Price = std::int32_t;
using Quantity = std::uint32_t;
using OrderId = std::uint64_t;

using OrderIds = std::vector<OrderId>;

enum class Side : std::uint8_t
{
    Buy,
    Sell
};

enum class OrderType : std::uint8_t
{
    Limit,
    Market
};

namespace Constants
{
    constexpr Price InvalidPrice = 0;
}
