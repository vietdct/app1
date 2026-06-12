#pragma once
#include <iostream>

#ifndef ASSERTION
#define ASSERTION(expr , msg) do { \
	if (!(expr)) { \
		std::cerr << "Assertion failed: " << #expr << ", file " << __FILE__ << ", line " << __LINE__  << "message: " << msg << "\n"; \
		std::abort(); \
	} \
} while (0)
#endif

#ifndef TIME_SET_FORMAT
#define TIME_SET_FORMAT "%Y-%m-%d %H:%M:%S"
#endif

#ifdef _DEBUG
#define LOG_INFO(msg) do {  \
	std::cout << "[" << __TIME__ << "] [INFO] [" << __FILE__ << ":" << __LINE__ << "] " \
	<< msg << std::endl; \
	} while (0)
#else
#define LOG_INFO(msg)
#endif

#ifdef _DEBUG
#define LOG_DEBUG(msg) do {  \
	std::cout << "[" << __TIME__ << "] [DEBUG] " << msg << std::endl; \
	} while (0)
#else
#define LOG_DEBUG(msg)
#endif

#ifdef _DEBUG
#define LOG_ERROR(msg) do {  \
	std::cout << "[" << __TIME__ << "] [ERROR] [" << __FILE__ << ":" << __LINE__ << "] " \
	<< msg << std::endl; \
	} while (0)
#else
#define LOG_ERROR(msg)
#endif


#ifndef EMPTY_STR
#define EMPTY_STR ""
#endif

#ifndef TO_LOWER
#define TO_LOWER(x) (Utils::to_lower(x))
#endif

#ifndef INDEX_OF
#define INDEX_OF(arr, val) (Utils::index_of(arr, val))
#endif
