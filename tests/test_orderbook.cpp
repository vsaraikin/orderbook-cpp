#include <gtest/gtest.h>
#include "Orderbook.h"

// Test fixture - provides fresh orderbook for each test
class OrderbookTest : public ::testing::Test {
protected:
    Orderbook book;
};

// ============================================================================
// Basic Order Operations
// ============================================================================

TEST_F(OrderbookTest, AddLimitOrderToEmptyBook) {
    auto trades = book.AddOrder(Order{1, Side::Buy, 100, 50});

    EXPECT_TRUE(trades.empty());
    EXPECT_EQ(book.Size(), 1);
    EXPECT_EQ(book.GetBestBid(), 100);
}

TEST_F(OrderbookTest, AddMultipleBidsAtDifferentPrices) {
    book.AddOrder(Order{1, Side::Buy, 100, 50});
    book.AddOrder(Order{2, Side::Buy, 99, 30});
    book.AddOrder(Order{3, Side::Buy, 101, 20});

    EXPECT_EQ(book.Size(), 3);
    EXPECT_EQ(book.GetBestBid(), 101);
}

TEST_F(OrderbookTest, AddMultipleAsksAtDifferentPrices) {
    book.AddOrder(Order{1, Side::Sell, 102, 40});
    book.AddOrder(Order{2, Side::Sell, 103, 20});
    book.AddOrder(Order{3, Side::Sell, 101, 30});

    EXPECT_EQ(book.Size(), 3);
    EXPECT_EQ(book.GetBestAsk(), 101);
}

TEST_F(OrderbookTest, MultipleOrdersSamePriceLevel) {
    book.AddOrder(Order{1, Side::Buy, 100, 20});
    book.AddOrder(Order{2, Side::Buy, 100, 30});
    book.AddOrder(Order{3, Side::Buy, 100, 40});

    EXPECT_EQ(book.Size(), 3);
    EXPECT_EQ(book.GetBestBid(), 100);
}

// ============================================================================
// Order Matching
// ============================================================================

TEST_F(OrderbookTest, MatchCrossingLimitOrders) {
    book.AddOrder(Order{1, Side::Sell, 100, 50});

    auto trades = book.AddOrder(Order{2, Side::Buy, 100, 30});

    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].bid.orderId, 2);
    EXPECT_EQ(trades[0].ask.orderId, 1);
    EXPECT_EQ(trades[0].bid.quantity, 30);
    EXPECT_EQ(book.Size(), 1);
}

TEST_F(OrderbookTest, PartialFillLeavesRemainder) {
    book.AddOrder(Order{1, Side::Sell, 100, 50});

    auto trades = book.AddOrder(Order{2, Side::Buy, 100, 30});

    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].bid.quantity, 30);
    EXPECT_EQ(book.Size(), 1);
}

TEST_F(OrderbookTest, FullFillRemovesBothOrders) {
    book.AddOrder(Order{1, Side::Sell, 100, 50});

    auto trades = book.AddOrder(Order{2, Side::Buy, 100, 50});

    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(book.Size(), 0);
}

TEST_F(OrderbookTest, LimitOrderNoMatchStaysInBook) {
    book.AddOrder(Order{1, Side::Buy, 100, 50});

    auto trades = book.AddOrder(Order{2, Side::Sell, 105, 30});

    EXPECT_TRUE(trades.empty());
    EXPECT_EQ(book.Size(), 2);
}

// ============================================================================
// Market Orders
// ============================================================================

TEST_F(OrderbookTest, MarketOrderMatchesBestPrice) {
    book.AddOrder(Order{1, Side::Sell, 102, 30});
    book.AddOrder(Order{2, Side::Sell, 101, 40});

    auto trades = book.AddOrder(Order{3, Side::Buy, 50});

    ASSERT_EQ(trades.size(), 2);
    EXPECT_EQ(trades[0].ask.price, 101);
    EXPECT_EQ(trades[0].bid.quantity, 40);
    EXPECT_EQ(trades[1].ask.price, 102);
    EXPECT_EQ(trades[1].bid.quantity, 10);
}

TEST_F(OrderbookTest, MarketOrderCrossesMultipleLevels) {
    book.AddOrder(Order{1, Side::Sell, 101, 30});
    book.AddOrder(Order{2, Side::Sell, 102, 40});
    book.AddOrder(Order{3, Side::Sell, 103, 50});

    auto trades = book.AddOrder(Order{4, Side::Buy, 100});

    ASSERT_EQ(trades.size(), 3);
    EXPECT_EQ(trades[0].ask.price, 101);
    EXPECT_EQ(trades[1].ask.price, 102);
    EXPECT_EQ(trades[2].ask.price, 103);
}

TEST_F(OrderbookTest, MarketOrderNotStoredInBook) {
    book.AddOrder(Order{1, Side::Sell, 100, 50});

    book.AddOrder(Order{2, Side::Buy, 30});

    EXPECT_EQ(book.Size(), 1);
}

// ============================================================================
// Order Cancellation
// ============================================================================

TEST_F(OrderbookTest, CancelExistingOrder) {
    book.AddOrder(Order{1, Side::Buy, 100, 50});

    bool cancelled = book.CancelOrder(1);

    EXPECT_TRUE(cancelled);
    EXPECT_EQ(book.Size(), 0);
}

TEST_F(OrderbookTest, CancelNonexistentOrder) {
    bool cancelled = book.CancelOrder(999);

    EXPECT_FALSE(cancelled);
}

TEST_F(OrderbookTest, CancelRemovesPriceLevelWhenEmpty) {
    book.AddOrder(Order{1, Side::Buy, 100, 50});
    book.AddOrder(Order{2, Side::Buy, 99, 30});

    book.CancelOrder(1);

    EXPECT_EQ(book.Size(), 1);
    EXPECT_EQ(book.GetBestBid(), 99);
}

// ============================================================================
// Price-Time Priority (FIFO)
// ============================================================================

TEST_F(OrderbookTest, FifoMatchingAtSamePrice) {
    book.AddOrder(Order{1, Side::Sell, 100, 20});
    book.AddOrder(Order{2, Side::Sell, 100, 30});

    auto trades = book.AddOrder(Order{3, Side::Buy, 100, 25});

    ASSERT_EQ(trades.size(), 2);
    EXPECT_EQ(trades[0].ask.orderId, 1);
    EXPECT_EQ(trades[0].bid.quantity, 20);
    EXPECT_EQ(trades[1].ask.orderId, 2);
    EXPECT_EQ(trades[1].bid.quantity, 5);
    EXPECT_EQ(book.Size(), 1);
}

TEST_F(OrderbookTest, PriceTimePriorityMaintained) {
    book.AddOrder(Order{1, Side::Sell, 100, 30});
    book.AddOrder(Order{2, Side::Sell, 100, 40});

    auto trades = book.AddOrder(Order{3, Side::Buy, 100, 50});

    ASSERT_EQ(trades.size(), 2);
    EXPECT_EQ(trades[0].ask.orderId, 1);
    EXPECT_EQ(trades[0].bid.quantity, 30);
    EXPECT_EQ(trades[1].ask.orderId, 2);
    EXPECT_EQ(trades[1].bid.quantity, 20);
}

// ============================================================================
// Edge Cases
// ============================================================================

TEST_F(OrderbookTest, BestBidAskOnEmptyBook) {
    EXPECT_EQ(book.GetBestBid(), Constants::InvalidPrice);
    EXPECT_EQ(book.GetBestAsk(), Constants::InvalidPrice);
}

TEST_F(OrderbookTest, DuplicateOrderIdRejected) {
    book.AddOrder(Order{1, Side::Buy, 100, 50});

    auto trades = book.AddOrder(Order{1, Side::Sell, 102, 30});

    EXPECT_TRUE(trades.empty());
    EXPECT_EQ(book.Size(), 1);
}

// ============================================================================
// Test Suite Summary
// ============================================================================

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
