#include <windows.h>
#include <thread>
#include <atomic>

#include "MarketFeed.cpp"


int main() {
    // Increase Process Priority for the whole app
    SetPriorityClass(GetCurrentProcess(), REALTIME_PRIORITY_CLASS);

    SPSCQueue<MarketTick> market_data_bus;
    std::atomic<bool> keep_running{true};

    MarketFeed feed;
    StrategyEngine strategy;

    // Launch threads
    std::thread feed_thread(&MarketFeed::run, &feed, std::ref(market_data_bus), std::ref(keep_running));
    std::thread strategy_thread(&StrategyEngine::run, &strategy, std::ref(market_data_bus), std::ref(keep_running));

    std::cout << "HFT Simulator Running. Press Enter to stop...\n";
    std::cin.get();

    keep_running = false;
    feed_thread.join();
    strategy_thread.join();

    return 0;
}
