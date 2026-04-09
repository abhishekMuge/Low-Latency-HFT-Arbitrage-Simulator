#pragma once
#include <atomic>
#include <vector>
#include <immintrin.h>


template<typename T, size_t Capacity = 65536>
class SPSCQueue
{
	static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be power of 2");
	alignas(64) std::atomic<size_t> write_idx{0};
	alignas(64) std::atomic<size_t> read_idx{0};

	T* buffer;
public:
	SPSCQueue()
	{
		buffer = new T[Capacity];
	}

	~SPSCQueue()
	{
		delete[] buffer;
	}

	//producer: Returns false if queue is full
	bool push(const T& item)
	{
		const size_t current_write = write_idx.load(std::memory_order_relaxed);
		const size_t next_write= (current_write + 1) & (Capacity - 1);

		if(next_write == read_idx.load(std::memory_order_acquire))
		{
			return false; /// queue full
		}
		buffer[current_write] = item;
		write_idx.store(next_write, std::memory_order_release);
		return true;
	}
	//consumer : Return false if queue is empty
	bool pop(T& item)
	{
		const size_t current_read = read_idx.load(std::memory_order_relaxed);
		if(current_read == write_idx.load(std::memory_order_acquire))
		{
			return false; /// Queue is empty write == read
		}

		item = buffer[current_read];
		read_idx.store((current_read + 1) & (Capacity - 1), std::memory_order_release);
		return true;
	}
};
