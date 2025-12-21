#include "Orderbook.h"
#include <iostream>
#include <cassert>

void PrintBookState(const Orderbook& book)
{
    std::cout << "Book size: " << book.Size() << " orders\n";
    std::cout << "Best bid: " << book.GetBestBid() << "\n";
    std::cout << "Best ask: " << book.GetBestAsk() << "\n";
    std::cout << "---\n";
}

void PrintTrades(const Trades& trades)
{
    if (trades.empty())
    {
        std::cout << "No trades\n";
        return;
    }

    for (const auto& trade : trades)
    {
        std::cout << "Trade: "
                  << "Bid[id=" << trade.bid.orderId << " price=" << trade.bid.price << "] "
                  << "Ask[id=" << trade.ask.orderId << " price=" << trade.ask.price << "] "
                  << "qty=" << trade.bid.quantity << "\n";
    }
}

int main()
{
    std::cout << "=== Orderbook Test ===\n\n";

    Orderbook book;

    std::cout << "Test 1: Add non-crossing limit orders\n";

    auto trades1 = book.AddOrder(Order{1, Side::Buy, 100, 50});
    assert(trades1.empty());

    auto trades2 = book.AddOrder(Order{2, Side::Buy, 99, 30});
    assert(trades2.empty());

    auto trades3 = book.AddOrder(Order{3, Side::Sell, 102, 40});
    assert(trades3.empty());

    auto trades4 = book.AddOrder(Order{4, Side::Sell, 103, 20});
    assert(trades4.empty());

    PrintBookState(book);
    assert(book.Size() == 4);
    assert(book.GetBestBid() == 100);
    assert(book.GetBestAsk() == 102);
    std::cout << "Test 1 PASSED\n\n";

    std::cout << "Test 2: Add crossing limit order (partial fill)\n";

    auto trades5 = book.AddOrder(Order{5, Side::Buy, 102, 100});

    PrintTrades(trades5);
    assert(trades5.size() == 1);
    assert(trades5[0].bid.orderId == 5);
    assert(trades5[0].ask.orderId == 3);
    assert(trades5[0].bid.quantity == 40);

    PrintBookState(book);
    assert(book.Size() == 4);
    assert(book.GetBestBid() == 102);
    assert(book.GetBestAsk() == 103);
    std::cout << "Test 2 PASSED\n\n";

    std::cout << "Test 3: Market sell order\n";

    auto trades6 = book.AddOrder(Order{6, Side::Sell, 50});

    PrintTrades(trades6);
    assert(trades6.size() == 1);
    assert(trades6[0].bid.orderId == 5);
    assert(trades6[0].bid.quantity == 50);

    PrintBookState(book);
    assert(book.GetBestBid() == 102);
    std::cout << "Test 3 PASSED\n\n";

    std::cout << "Test 4: Cancel order\n";

    bool cancelled = book.CancelOrder(1);
    assert(cancelled);

    bool cancelled2 = book.CancelOrder(1);
    assert(!cancelled2);

    PrintBookState(book);
    std::cout << "Test 4 PASSED\n\n";

    std::cout << "Test 5: Market order consuming multiple levels\n";

    book.AddOrder(Order{7, Side::Sell, 104, 100});
    book.AddOrder(Order{8, Side::Sell, 105, 100});

    auto trades7 = book.AddOrder(Order{9, Side::Buy, 300});

    PrintTrades(trades7);

    assert(trades7.size() == 3);
    assert(book.GetBestAsk() == Constants::InvalidPrice);

    PrintBookState(book);
    std::cout << "Test 5 PASSED\n\n";

    std::cout << "=== All tests PASSED ===\n";

    return 0;
}
