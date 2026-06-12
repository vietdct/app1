#pragma once
#include "pch.h"
#include <chrono>
#include <thread>
#include <atomic>

class Debouncer {
    std::atomic<int> m_counter{0};
public:
    template<typename Func>
    void run(int delay_ms, Func task) {
        int current = ++m_counter;
        std::thread([this, current, delay_ms, task]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
            if (current == m_counter) {
                task();
            }
        }).detach();
    }
};
