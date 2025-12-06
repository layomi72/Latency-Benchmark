#include <iostream>
#include <vector>
#include <deque>
#include <map>
#include <unordered_map>
#include <chrono>
#include <random>
#include <cstdint>

const size_t NUM_OPERATIONS = 1000000;

template<typename Container>
void benchmark_container(const std::string& name, Container& container) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 1000000);
    
    // Insert benchmark
    auto start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < NUM_OPERATIONS; ++i) {
        container.push_back(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto insert_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    // Access benchmark
    start = std::chrono::high_resolution_clock::now();
    volatile int sum = 0;
    for (size_t i = 0; i < NUM_OPERATIONS; i += 100) {
        sum += container[i];
    }
    end = std::chrono::high_resolution_clock::now();
    auto access_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << name << ":" << std::endl;
    std::cout << "  Insert: " << insert_time.count() << " ms" << std::endl;
    std::cout << "  Access: " << access_time.count() << " ms" << std::endl;
    std::cout << std::endl;
}

void benchmark_map() {
    std::map<int, int> map_container;
    std::unordered_map<int, int> unordered_map_container;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 1000000);
    
    // std::map insert
    auto start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < NUM_OPERATIONS; ++i) {
        map_container[i] = i;
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto map_insert = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    // std::unordered_map insert
    start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < NUM_OPERATIONS; ++i) {
        unordered_map_container[i] = i;
    }
    end = std::chrono::high_resolution_clock::now();
    auto umap_insert = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    // std::map lookup
    start = std::chrono::high_resolution_clock::now();
    volatile int sum = 0;
    for (size_t i = 0; i < NUM_OPERATIONS; i += 10) {
        sum += map_container[i];
    }
    end = std::chrono::high_resolution_clock::now();
    auto map_lookup = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    // std::unordered_map lookup
    start = std::chrono::high_resolution_clock::now();
    sum = 0;
    for (size_t i = 0; i < NUM_OPERATIONS; i += 10) {
        sum += unordered_map_container[i];
    }
    end = std::chrono::high_resolution_clock::now();
    auto umap_lookup = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "std::map:" << std::endl;
    std::cout << "  Insert: " << map_insert.count() << " ms" << std::endl;
    std::cout << "  Lookup: " << map_lookup.count() << " ms" << std::endl;
    std::cout << std::endl;
    
    std::cout << "std::unordered_map:" << std::endl;
    std::cout << "  Insert: " << umap_insert.count() << " ms" << std::endl;
    std::cout << "  Lookup: " << umap_lookup.count() << " ms" << std::endl;
    std::cout << std::endl;
}

int main() {
    std::cout << "C++ Data Structure Benchmarks" << std::endl;
    std::cout << "Operations: " << NUM_OPERATIONS << std::endl;
    std::cout << "=" << std::string(50, '=') << std::endl;
    std::cout << std::endl;
    
    // Vector benchmark
    std::vector<int> vec;
    benchmark_container("std::vector", vec);
    
    // Deque benchmark
    std::deque<int> deq;
    benchmark_container("std::deque", deq);
    
    // Map benchmarks
    benchmark_map();
    
    return 0;
}

