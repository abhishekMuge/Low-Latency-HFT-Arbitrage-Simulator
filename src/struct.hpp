#pragma once

#ifndef STRUCT_HPP_
#define STRUCT_HPP_

#include <cstdint>

struct alignas(64) MarketTick {
    uint64_t timestamp;
    uint64_t symbol;
    double bid_price;
    double ask_price;
    int bid_size;
    int ask_size;
};

struct LogMessage
{
	uint64_t timestamp;
	char message[64];
	double value;
};

#endif /* STRUCT_HPP_ */
