#pragma once

#include <map>
#include <unordered_map>
#include <list>
#include <memory_resource>

#include "Types.hpp"
#include "Order.hpp"
#include "Trade.hpp"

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
        OrderPointers::iterator location;
    };

    static constexpr size_t BUFFER_SIZE = 64'000'000;
    std::unique_ptr<unsigned char[]> buffer_;
    std::pmr::monotonic_buffer_resource pool_;

    using BidLevels = std::pmr::map<Price, std::pmr::list<Order>, std::greater<Price>>;
    using AskLevels = std::pmr::map<Price, std::pmr::list<Order>, std::less<Price>>;

    BidLevels bids_;
    AskLevels asks_;
    std::pmr::unordered_map<OrderId, OrderEntry> orders_;

    bool CanMatch(Side side, Price price) const;
    void MatchOrder(Order& order, Trades& trades);

    template<typename Levels>
    void MatchOrderAgainst(Order& order, Levels& levels, Trades& trades);

    void InsertOrder(Order order);
    void RemoveOrder(OrderId orderId, const OrderEntry& entry);
};
