#pragma once

#include <bitset>
#include "component.hpp"

namespace zurvan {
    using Mask = std::bitset<256>;

    template<typename... T>
    void mask_set_components(Mask& mask);
}
