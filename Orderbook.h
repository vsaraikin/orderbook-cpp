#pragma once

#include <map>
#include <unordered_map>
#include <list>

#include "Types.h"
#include "Order.h"
#include "Trade.h"

class Orderbook
{
public:
    Orderbook();
    ~Orderbook();

    Orderbook(const Orderbook&) = delete;
    Orderbook& operator=(const Orderbook&) = delete;
    Orderbook(Orderbook&&) = delete;
    Orderbook& operator=(Orderbook&&) = delete;

    Trades AddOrder(Order order);
    bool CancelOrder(OrderId orderId);
    std::size_t Size() const;
    Price GetBestBid() const;
    Price GetBestAsk() const;

private:
    struct OrderEntry
    {
        OrderPointer order;
        OrderPointers::iterator location;
    };

    using BidLevels = std::map<Price, OrderPointers, std::greater<Price>>;
    using AskLevels = std::map<Price, OrderPointers, std::less<Price>>;

    BidLevels bids_;
    AskLevels asks_;
    std::unordered_map<OrderId, OrderEntry> orders_;

    bool CanMatch(Side side, Price price) const;
    void MatchOrder(Order& order, Trades& trades);

    template<typename Levels>
    void MatchOrderAgainst(Order& order, Levels& levels, Trades& trades);

    void InsertOrder(Order order);
    void RemoveOrder(OrderId orderId, const OrderEntry& entry);
};
