#include "Orderbook.hpp"
#include <iostream>

int main()
{
    Orderbook book;

    book.AddOrder(Order{1, Side::Buy, 100, 50});
    book.AddOrder(Order{2, Side::Buy, 99, 30});
    book.AddOrder(Order{3, Side::Sell, 102, 40});
    book.AddOrder(Order{4, Side::Sell, 103, 20});

    std::cout << "Orders: " << book.Size() << "\n";
    std::cout << "Best bid: " << book.GetBestBid() << "\n";
    std::cout << "Best ask: " << book.GetBestAsk() << "\n\n";

    auto trades = book.AddOrder(Order{5, Side::Buy, 102, 100});

    std::cout << "Matched " << trades.size() << " trades\n";
    for (const auto& t : trades) {
        std::cout << "  " << t.bid.quantity << " @ " << t.ask.price << "\n";
    }

    return 0;
}
