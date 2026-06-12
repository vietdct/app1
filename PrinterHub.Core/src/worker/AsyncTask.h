#pragma once
#include <functional>
#include <future>
#include <vector>
#include <memory>
#include "io/FileReader.h"
#include "io/FileWriter.h"
#include <thread>
#include <utility>

namespace PrinterHub::Core
{
    class AsyncTask
    {
    public:
        // Run arbitrary task on background thread
        template <typename F>
        static void Run(F&& task)
        {
            // Make a copy of the callable into the thread
            std::thread([task = std::forward<F>(task)]() mutable
            {
                task();
            }).detach();
        }

        template <typename... Fns>
        static void RunAsyncAndWait(Fns... tasks)
        {
            std::vector<std::future<void>> futures;

            (futures.push_back(std::async(std::launch::async, tasks)), ...);

            for (auto& f : futures)
            {
                f.get();
            }
        }
        
        static void WaitFor(uint8_t milliseconds)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
        }
        
        static void WaitUntil(const std::function<bool()>& condition)
        {
            while (!condition())
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(34));
            }
        }

        static void RunDebounced(std::function<void()> task, int delayMs)
        {
        }
    };
}
