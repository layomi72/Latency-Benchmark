#include <iostream>
#include <vector>
#include <unordered_map>
#include <chrono>
#include <cstdint>
#include <random>

struct Order {
    uint64_t id;
    double price;
    uint64_t quantity;
    bool is_buy;
    
    Order(uint64_t id, double price, uint64_t qty, bool buy)
        : id(id), price(price), quantity(qty), is_buy(buy) {}
};

class OrderProcessor {
private:
    std::unordered_map<uint64_t, Order> orders_;
    std::vector<Order> order_list_;
    uint64_t total_processed_;
    
public:
    OrderProcessor() : total_processed_(0) {}
    
    void add_order(const Order& order) {
        orders_[order.id] = order;
        order_list_.push_back(order);
        total_processed_++;
    }
    
    bool cancel_order(uint64_t id) {
        auto it = orders_.find(id);
        if (it != orders_.end()) {
            orders_.erase(it);
            total_processed_++;
            return true;
        }
        return false;
    }
    
    void process_orders(size_t num_orders) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> price_dist(100.0, 200.0);
        std::uniform_int_distribution<uint64_t> qty_dist(1, 1000);
        std::uniform_int_distribution<int> side_dist(0, 1);
        
        for (size_t i = 0; i < num_orders; ++i) {
            Order order(i, price_dist(gen), qty_dist(gen), side_dist(gen) == 0);
            add_order(order);
        }
        
        // Cancel some orders
        for (size_t i = 0; i < num_orders / 10; ++i) {
            uint64_t cancel_id = i * 10;
            cancel_order(cancel_id);
        }
    }
    
    uint64_t get_total_processed() const {
        return total_processed_;
    }
};

int main(int argc, char* argv[]) {
    size_t iterations = 1000000;
    
    if (argc > 1) {
        iterations = std::stoull(argv[1]);
    }
    
    std::cout << "C++ Order Processing Benchmark" << std::endl;
    std::cout << "Processing " << iterations << " orders..." << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    OrderProcessor processor;
    processor.process_orders(iterations);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "Time elapsed: " << duration.count() << " ms" << std::endl;
    std::cout << "Orders processed: " << processor.get_total_processed() << std::endl;
    std::cout << "Throughput: " << (iterations * 1000.0 / duration.count()) << " orders/sec" << std::endl;
    
    return 0;
}

