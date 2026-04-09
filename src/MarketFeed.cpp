
#include <iostream>
#include <windows.h>
#include "SPSCQueue.hpp"
#include "struct.hpp"
#include "Logger.hpp"


class MarketFeed {
private:
    uint64_t state = 0x12345678;
    // Fast XORShift for price generation
    uint64_t next_rand() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return state;
    }

public:
    void run(SPSCQueue<MarketTick>& queue, std::atomic<bool>& keep_running) {
        // Step 1: Thread Pinning (Windows)
        SetThreadAffinityMask(GetCurrentThread(), 1 << 0); // Core 0
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);

        std::cout << "[Feed] Started on Core 0\n";

        while (keep_running.load(std::memory_order_relaxed)) {
            MarketTick tick;
            tick.timestamp = __rdtsc(); // Capture hardware clock immediately
            tick.symbol = 101;       // Imagine 101 = AAPL

            // Generate synthetic price: 150.00 + small random offset
            double base_price = 150.00 + (next_rand() % 100) / 100.0;
            tick.bid_price = base_price;
            tick.ask_price = base_price + 0.01;
//            std::cout << "Send to queue" << tick.bid_price << "+" << tick.ask_price << std::endl;
            // Busy-wait push: if queue is full, spin until space opens
            while (!queue.push(tick)) {
                _mm_pause();
            }
        }
    }
};

class StrategyEngine {
private:
	AsyncLogger *logger_;
public:

    void run(SPSCQueue<MarketTick>& queue, std::atomic<bool>& keep_running) {
        // Step 1: Thread Pinning
        SetThreadAffinityMask(GetCurrentThread(), 1 << 2); // Core 2 (Skip Core 1 to avoid Hyperthreading interference)
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);

        MarketTick tick;
        uint64_t total_latency = 0;
        uint64_t count = 0;
        logger_ = new AsyncLogger();
        std::cout << "[Strategy] Started on Core 2\n";

        while (keep_running.load(std::memory_order_relaxed)) {
            if (queue.pop(tick)) {
                uint64_t end_time = __rdtsc();
                // --- STRATEGY LOGIC START ---
                // Simple Alpha: If Ask < 150.05, "Buy"
                if (tick.ask_price < 150.05) {
//                	std::cout << "buy hit" << std::endl;
                	logger_->log("BUY_SIGNAL", tick.ask_price);
                }
                else
                {
//                	std::cout << "Sell hit" << std::endl;
                	logger_->log("SELL_SIGNAL", tick.bid_price);
                }

                // --- STRATEGY LOGIC END ---

                total_latency += (end_time - tick.timestamp);
                count++;
            } else {
                _mm_pause(); // Keep the CPU pipeline cool while empty
            }
        }
    }
};

