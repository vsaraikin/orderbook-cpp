#include "Orderbook.h"

Orderbook::Orderbook() = default;
Orderbook::~Orderbook() = default;

std::size_t Orderbook::Size() const
{
    return orders_.size();
}

Price Orderbook::GetBestBid() const
{
    if (bids_.empty())
        return Constants::InvalidPrice;
    return bids_.begin()->first;
}

Price Orderbook::GetBestAsk() const
{
    if (asks_.empty())
        return Constants::InvalidPrice;
    return asks_.begin()->first;
}

bool Orderbook::CanMatch(const Side side, const Price price) const
{
    if (side == Side::Buy)
    {
        if (asks_.empty())
            return false;

        if (price == Constants::InvalidPrice)
            return true;

        const auto& [bestAsk, _] = *asks_.begin();
        return price >= bestAsk;
    }
    else
    {
        if (bids_.empty())
            return false;

        if (price == Constants::InvalidPrice)
            return true;

        const auto& [bestBid, _] = *bids_.begin();
        return price <= bestBid;
    }
}

void Orderbook::MatchOrder(Order& order, Trades& trades)
{
    if (order.GetSide() == Side::Buy)
        MatchOrderAgainst(order, asks_, trades);
    else
        MatchOrderAgainst(order, bids_, trades);
}

template<typename Levels>
void Orderbook::MatchOrderAgainst(Order& order, Levels& levels, Trades& trades)
{
    const bool isBuyer = (order.GetSide() == Side::Buy);

    while (!order.IsFilled() && !levels.empty())
    {
        auto bestLevelIt = levels.begin();
        Price levelPrice = bestLevelIt->first;
        OrderPointers& levelOrders = bestLevelIt->second;

        if (order.GetOrderType() == OrderType::Limit)
        {
            bool priceOk = isBuyer
                ? (order.GetPrice() >= levelPrice)
                : (order.GetPrice() <= levelPrice);
            if (!priceOk)
                break;
        }

        while (!order.IsFilled() && !levelOrders.empty())
        {
            OrderPointer& maker = levelOrders.front();

            Quantity matchQty = std::min(
                order.GetRemainingQuantity(),
                maker->GetRemainingQuantity()
            );

            order.Fill(matchQty);
            maker->Fill(matchQty);

            Trade trade;
            if (isBuyer)
            {
                trade.bid = TradeInfo{order.GetOrderId(), order.GetPrice(), matchQty};
                trade.ask = TradeInfo{maker->GetOrderId(), maker->GetPrice(), matchQty};
            }
            else
            {
                trade.bid = TradeInfo{maker->GetOrderId(), maker->GetPrice(), matchQty};
                trade.ask = TradeInfo{order.GetOrderId(), order.GetPrice(), matchQty};
            }
            trades.push_back(trade);

            if (maker->IsFilled())
            {
                orders_.erase(maker->GetOrderId());
                levelOrders.pop_front();
            }
        }

        if (levelOrders.empty())
        {
            levels.erase(bestLevelIt);
        }
    }
}

template void Orderbook::MatchOrderAgainst<Orderbook::AskLevels>(Order&, AskLevels&, Trades&);
template void Orderbook::MatchOrderAgainst<Orderbook::BidLevels>(Order&, BidLevels&, Trades&);

void Orderbook::InsertOrder(Order order)
{
    Price price = order.GetPrice();
    Side side = order.GetSide();
    OrderId orderId = order.GetOrderId();

    OrderPointer orderPtr = std::make_shared<Order>(std::move(order));

    if (side == Side::Buy)
    {
        OrderPointers& levelOrders = bids_[price];
        levelOrders.push_back(orderPtr);

        auto it = std::prev(levelOrders.end());
        orders_[orderId] = OrderEntry{orderPtr, it};
    }
    else
    {
        OrderPointers& levelOrders = asks_[price];
        levelOrders.push_back(orderPtr);

        auto it = std::prev(levelOrders.end());
        orders_[orderId] = OrderEntry{orderPtr, it};
    }
}

void Orderbook::RemoveOrder(OrderId orderId, const OrderEntry& entry)
{
    Side side = entry.order->GetSide();
    Price price = entry.order->GetPrice();

    if (side == Side::Buy)
    {
        auto levelIt = bids_.find(price);
        if (levelIt != bids_.end())
        {
            OrderPointers& levelOrders = levelIt->second;
            levelOrders.erase(entry.location);

            if (levelOrders.empty())
            {
                bids_.erase(levelIt);
            }
        }
    }
    else
    {
        auto levelIt = asks_.find(price);
        if (levelIt != asks_.end())
        {
            OrderPointers& levelOrders = levelIt->second;
            levelOrders.erase(entry.location);

            if (levelOrders.empty())
            {
                asks_.erase(levelIt);
            }
        }
    }

    orders_.erase(orderId);
}

Trades Orderbook::AddOrder(Order order)
{
    Trades trades;

    if (orders_.find(order.GetOrderId()) != orders_.end())
    {
        return { };
    }

    if (CanMatch(order.GetSide(), order.GetPrice()))
    {
        MatchOrder(order, trades);
    }

    if (!order.IsFilled() && order.GetOrderType() == OrderType::Limit)
    {
        InsertOrder(std::move(order));
    }

    return trades;
}

bool Orderbook::CancelOrder(OrderId orderId)
{
    auto it = orders_.find(orderId);
    if (it == orders_.end())
    {
        return false;
    }

    RemoveOrder(orderId, it->second);
    return true;
}
