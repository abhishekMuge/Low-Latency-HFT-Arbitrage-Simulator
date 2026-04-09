
# Low-Latency HFT Arbitrage Simulator

A high-performance, multi-threaded market data processing and strategy engine built in C++. This project demonstrates **mechanical sympathy** by leveraging lock-free synchronization, thread pinning, and cache-aware data structures to achieve sub-microsecond latency on Windows.

## 🚀 Key Features

* **Lock-Free SPSC Transport:** A custom Single-Producer Single-Consumer ring buffer using `std::atomic` with **Acquire-Release** semantics to eliminate mutex contention.
* **Asynchronous Logging:** Strategy execution is never blocked by Disk I/O. A dedicated background thread drains log events from a lock-free queue.
* **Deterministic Thread Pinning:** Uses `SetThreadAffinityMask` to isolate the Feed, Strategy, and Logger threads on specific physical CPU cores to minimize context switching and cache misses.
* **Zero-Allocation Hot Path:** No `new`, `malloc`, or `std::vector` resizing occurs during the trading loop to prevent non-deterministic pauses from the Heap Manager.
* **Nano-second Precision:** Latency measurement using the hardware `__rdtsc()` (Read Time Stamp Counter) for the highest possible timing resolution.

## 🏗️ Architecture

The system is divided into three primary "Hot" components:

1.  **Market Feed (Producer):** Simulates a high-frequency tick stream using an ultra-fast XORShift RNG.
2.  **Strategy Engine (Consumer):** Evaluates price discrepancies and generates signals based on a pre-defined threshold.
3.  **Async Logger (Drain):** Persists execution data to disk without stalling the trading logic.



## 🛠️ Performance Tuning (Windows)

To achieve the best results on a Windows environment, the following optimizations are applied:
* **Priority Class:** Process set to `REALTIME_PRIORITY_CLASS`.
* **Thread Priority:** Hot threads set to `THREAD_PRIORITY_TIME_CRITICAL`.
* **Cache Alignment:** Critical structures use `alignas(64)` to prevent **False Sharing** between CPU cores.

## 📋 Prerequisites

* **Compiler:** MSVC (Visual Studio 2019+) or MinGW-w64.
* **OS:** Windows 10/11 (Required for Win32 Threading API).
* **Hardware:** Minimum 4 Logical Cores (for optimal thread isolation).

## 🚀 Getting Started

1.  **Build:** Compile in **Release Mode**. Debug mode will introduce significant jitter and slow down the atomic operations.
2.  **Run as Administrator:** Necessary for the process to successfully request `REALTIME` priority and manage thread affinity.
3.  **Observe:** Check `hft_execution.log` for strategy hits and monitor the console for p50/p99 latency statistics.

## 📊 Performance Metrics (Example)

| Metric | Latency (Cycles/NS) |
| :--- | :--- |
| **Median (p50)** | ~200 - 400 ns |
| **Tail (p99)** | < 1000 ns |
| **Throughput** | ~2M+ Ticks/Sec |
