#pragma once
#define __STDC_WANT_LIB_EXT1__ 1

#include <iostream>
#include <iomanip>
#include <thread>
#include <string>
#include <fstream>
#include "struct.hpp"
#include "SPSCQueue.hpp"
#include <windows.h>

class AsyncLogger {
private:
	SPSCQueue<LogMessage, 1024> log_queue;
	std::atomic<bool> running{true};
	std::thread background_thread;

public:

	AsyncLogger()
	{
		background_thread = std::thread(&AsyncLogger::flush_to_disk, this);
	}

	~AsyncLogger()
	{
		running = false;
		if(background_thread.joinable()) background_thread.join();
	}

	void log(const char* buffer, double value)
	{
		LogMessage log;
		log.timestamp = __rdtsc();
		log.value = value;
		strncpy_s(log.message, buffer, 63);
		log_queue.push(log);
	}

private:
	void flush_to_disk()
	{
		// Pin logger to the last core (Core 3) to stay out of the way
//		SetThreadAffinityMask(GetCurrentThread(), 1 << 3);

		std::ofstream log_file("hft_execution.log");
		LogMessage l;
		std::cout << "Started Logger Thread";
		while (running || !log_queue.pop(l)) {
			if (log_queue.pop(l)) {
				log_file << "TS:" << l.timestamp
						 << " | MSG:" << l.message
						 << " | VAL:" << std::fixed << std::setprecision(5) << l.value
						 << "\n";
			} else {
				// Background thread can sleep; it's not time-critical
				std::this_thread::sleep_for(std::chrono::milliseconds(10));
			}
		}
		log_file.flush();
	}
};
