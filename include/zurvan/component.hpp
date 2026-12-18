#pragma once

#include <atomic>
#include <cstdint>

namespace zurvan {
    inline std::atomic<std::size_t> component_id_counter{0};

    template<typename T>
    std::size_t get_component_id();
}