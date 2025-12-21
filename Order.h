#pragma once

#include "Types.h"
#include <stdexcept>
#include <memory>
#include <list>

class Order
{
public:
    Order(OrderId orderId, Side side, Price price, Quantity quantity)
        : orderId_{orderId}
        , side_{side}
        , type_{OrderType::Limit}
        , price_{price}
        , initialQuantity_{quantity}
        , remainingQuantity_{quantity}
    {
    }

    Order(OrderId orderId, Side side, Quantity quantity)
        : orderId_{orderId}
        , side_{side}
        , type_{OrderType::Market}
        , price_{Constants::InvalidPrice}
        , initialQuantity_{quantity}
        , remainingQuantity_{quantity}
    {
    }

    OrderId GetOrderId() const { return orderId_; }
    Side GetSide() const { return side_; }
    OrderType GetOrderType() const { return type_; }
    Price GetPrice() const { return price_; }
    Quantity GetInitialQuantity() const { return initialQuantity_; }
    Quantity GetRemainingQuantity() const { return remainingQuantity_; }

    Quantity GetFilledQuantity() const
    {
        return initialQuantity_ - remainingQuantity_;
    }

    bool IsFilled() const { return remainingQuantity_ == 0; }

    void Fill(Quantity quantity)
    {
        if (quantity > remainingQuantity_)
        {
            throw std::logic_error("Cannot fill order: quantity exceeds remaining");
        }
        remainingQuantity_ -= quantity;
    }

private:
    OrderId orderId_;
    Side side_;
    OrderType type_;
    Price price_;
    Quantity initialQuantity_;
    Quantity remainingQuantity_;
};

using OrderPointer = std::shared_ptr<Order>;
using OrderPointers = std::list<OrderPointer>;
