"""
Python data structure benchmarks.
"""

import time
import random
from collections import deque

NUM_OPERATIONS = 1000000


def benchmark_list():
    """Benchmark Python list."""
    container = []
    
    # Insert benchmark
    start = time.time()
    for i in range(NUM_OPERATIONS):
        container.append(i)
    insert_time = (time.time() - start) * 1000
    
    # Access benchmark
    start = time.time()
    sum_val = 0
    for i in range(0, NUM_OPERATIONS, 100):
        sum_val += container[i]
    access_time = (time.time() - start) * 1000
    
    print("list:")
    print(f"  Insert: {insert_time:.2f} ms")
    print(f"  Access: {access_time:.2f} ms")
    print()


def benchmark_deque():
    """Benchmark collections.deque."""
    container = deque()
    
    # Insert benchmark
    start = time.time()
    for i in range(NUM_OPERATIONS):
        container.append(i)
    insert_time = (time.time() - start) * 1000
    
    # Access benchmark
    start = time.time()
    sum_val = 0
    for i in range(0, NUM_OPERATIONS, 100):
        sum_val += container[i]
    access_time = (time.time() - start) * 1000
    
    print("deque:")
    print(f"  Insert: {insert_time:.2f} ms")
    print(f"  Access: {access_time:.2f} ms")
    print()


def benchmark_dict():
    """Benchmark Python dict."""
    container = {}
    
    # Insert benchmark
    start = time.time()
    for i in range(NUM_OPERATIONS):
        container[i] = i
    insert_time = (time.time() - start) * 1000
    
    # Lookup benchmark
    start = time.time()
    sum_val = 0
    for i in range(0, NUM_OPERATIONS, 10):
        sum_val += container[i]
    lookup_time = (time.time() - start) * 1000
    
    print("dict:")
    print(f"  Insert: {insert_time:.2f} ms")
    print(f"  Lookup: {lookup_time:.2f} ms")
    print()


def main():
    """Run all benchmarks."""
    print("Python Data Structure Benchmarks")
    print(f"Operations: {NUM_OPERATIONS}")
    print("=" * 50)
    print()
    
    benchmark_list()
    benchmark_deque()
    benchmark_dict()


if __name__ == "__main__":
    main()

