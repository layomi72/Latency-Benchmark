# Latency Benchmarks: C++ vs Python

Performance benchmarking suite comparing C++ and Python implementations for high-frequency trading operations. Demonstrates systems-level understanding of performance characteristics, memory management, and why HFT systems use C++.

## Overview

This project benchmarks critical operations used in trading systems:
- Order processing throughput
- Data structure performance (vector vs deque, map vs unordered_map)
- Memory allocation patterns
- Cache locality effects
- Branch prediction impact

## Features

- **Order Processing Benchmarks**: Process 1M+ orders in both languages
- **Data Structure Comparison**: STL containers vs Python equivalents
- **Memory Profiling**: Allocation patterns and cache behavior
- **Performance Analysis**: Detailed timing and throughput metrics
- **Visualization**: Graphs comparing C++ vs Python performance

## Project Structure

```
latency-benchmarks/
├── cpp/
│   ├── order_processor.cpp    # C++ order processing benchmark
│   ├── data_structure_bench.cpp  # STL container benchmarks
│   ├── CMakeLists.txt
│   └── results/
├── python/
│   ├── order_processor.py     # Python order processing benchmark
│   ├── data_structure_bench.py  # Python container benchmarks
│   └── results/
├── analysis/
│   ├── compare_results.py     # Compare and visualize results
│   └── report_generator.py    # Generate performance report
├── requirements.txt
└── README.md
```

## Building

### C++ Benchmarks

```bash
cd cpp
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

### Python Benchmarks

```bash
pip install -r requirements.txt
```

## Running Benchmarks

### C++

```bash
cd cpp/build
./order_processor --iterations 1000000
./data_structure_bench
```

### Python

```bash
cd python
python order_processor.py --iterations 1000000
python data_structure_bench.py
```

## Results

Typical performance differences observed:

| Operation | C++ | Python | Speedup |
|-----------|-----|--------|---------|
| Order Processing (1M orders) | ~50ms | ~2000ms | 40x |
| Map Lookup (1M operations) | ~100ms | ~500ms | 5x |
| Vector Operations | ~10ms | ~50ms | 5x |

*Results vary by hardware and compiler optimizations*

## Key Findings

### Why C++ is Faster

1. **Compiled vs Interpreted**: C++ compiles to native machine code
2. **Memory Management**: Direct control over allocations, no GC pauses
3. **Cache Locality**: Better data structure layout
4. **Branch Prediction**: CPU can better predict branches in compiled code
5. **Zero-Cost Abstractions**: STL overhead is minimal

### Python Optimizations

- NumPy can approach C++ speeds for vectorized operations
- PyPy JIT can provide 2-10x speedup
- Cython can bridge the gap for critical paths

## Analysis

The `analysis/` directory contains scripts to:
- Compare benchmark results
- Generate performance reports
- Create visualizations
- Identify bottlenecks

## Use Cases

This benchmarking suite demonstrates:
- Understanding of performance characteristics
- Systems-level programming knowledge
- Profiling and optimization skills
- Trade-offs between development speed and execution speed

## Future Enhancements

- Multi-threading benchmarks
- Memory bandwidth tests
- SIMD optimizations
- JIT compiler comparisons (PyPy, Numba)
- Real-world trading system benchmarks

## License

Open source for educational and portfolio purposes.

