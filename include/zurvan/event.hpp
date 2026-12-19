#pragma once

#include <memory>
#include <unordered_map>
#include "column.hpp"
#include <atomic>
#include <mutex>

namespace zurvan {
    inline std::atomic<std::size_t> event_id_counter{0};

    template<typename T>
    std::size_t get_event_id();

    class Events {
    private:
        std::unordered_map<std::size_t, std::unique_ptr<IColumn>> pending;
        std::unordered_map<std::size_t, std::unique_ptr<IColumn>> current;
        std::mutex mu;

    public:
        template<typename T>
        void push(T& event);

        template<typename T, typename F>
        void on_event(F&& callback);

        void apply();
    };
}
