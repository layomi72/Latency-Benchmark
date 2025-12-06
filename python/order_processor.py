"""
Python order processing benchmark.
"""

import time
import random
import sys
from collections import deque


class Order:
    """Simple order class."""
    def __init__(self, order_id, price, quantity, is_buy):
        self.id = order_id
        self.price = price
        self.quantity = quantity
        self.is_buy = is_buy


class OrderProcessor:
    """Order processor for benchmarking."""
    
    def __init__(self):
        self.orders = {}
        self.order_list = []
        self.total_processed = 0
    
    def add_order(self, order):
        """Add an order."""
        self.orders[order.id] = order
        self.order_list.append(order)
        self.total_processed += 1
    
    def cancel_order(self, order_id):
        """Cancel an order."""
        if order_id in self.orders:
            del self.orders[order_id]
            self.total_processed += 1
            return True
        return False
    
    def process_orders(self, num_orders):
        """Process a batch of orders."""
        for i in range(num_orders):
            order = Order(
                i,
                random.uniform(100.0, 200.0),
                random.randint(1, 1000),
                random.choice([True, False])
            )
            self.add_order(order)
        
        # Cancel some orders
        for i in range(0, num_orders, 10):
            self.cancel_order(i)


def main():
    """Run benchmark."""
    iterations = 1000000
    
    if len(sys.argv) > 1:
        iterations = int(sys.argv[1])
    
    print("Python Order Processing Benchmark")
    print(f"Processing {iterations} orders...")
    
    start_time = time.time()
    
    processor = OrderProcessor()
    processor.process_orders(iterations)
    
    end_time = time.time()
    duration_ms = (end_time - start_time) * 1000
    
    print(f"Time elapsed: {duration_ms:.2f} ms")
    print(f"Orders processed: {processor.total_processed}")
    print(f"Throughput: {iterations * 1000.0 / duration_ms:.2f} orders/sec")


if __name__ == "__main__":
    main()

