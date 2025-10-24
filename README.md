# C++ HFT Order Book Implementation

Some draft to how implement order book in C++ 23.

## Key Requierements

- Add Order: O(log M) if a new price level is created (where M is number of price levels), otherwise O(1) when adding to an existing price level.
- Cancel Order: O(1) (using direct access via order ID to remove from its price-level list).
- Execute Order: O(1) (removing the best order from the top of a list and updating pointers).
- Best Bid/Offer Query: O(1) (maintained via pointers to highest buy and lowest sell).

## Architecture

TODO: describe this better

1. Hashmap
2. **AVL Tree** for price levels, update BBO pointers on each insert/delete so those queries stay O(1).
3. **BST** for price levels and **`std::unordered_map`** for quick ID lookups
4. **van Emde tree** for price levels

- Separate container for bid and asks using either st::map or AVL tree
- Each price level contains double linked list of orders (FIFO)
- Hash table for orderID



SFINAE

TODO: diagram

### How to maange concurrency?

### How did I realise that?

- 

## Testing and performance

TODO: market data generator with different order types to measure throughtput


 
## Insipirations

## References

- [Classics](https://web.archive.org/web/20110410160306/http://howtohft.wordpress.com:80/2011/02/15/how-to-build-a-fast-limit-order-book#:~:text=Add%20%E2%80%93%20O,1)


TODO: Other language implementations -- rust, go