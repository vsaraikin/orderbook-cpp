#pragma once

#include "Types.h"
#include <vector>

struct TradeInfo
{
    OrderId orderId;
    Price price;
    Quantity quantity;
};

struct Trade
{
    TradeInfo bid;
    TradeInfo ask;
};

using Trades = std::vector<Trade>;
