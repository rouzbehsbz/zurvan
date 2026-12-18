#pragma once

#include <cstdint>
#include <vector>

namespace zurvan {
    class IColumn {
    public:
        virtual ~IColumn() = default;
        virtual void resize(std::size_t size) = 0;
        virtual void remove(std::size_t row) = 0;
    };

    template <typename T>
    class Column: public IColumn {
    private:
        std::vector<T> data;

    public:
        void set(std::size_t row, T value);
        std::optional<T&> get(std::size_t row);

        void resize(std::size_t size) override;
        void remove(std::size_t row) override;
    };
}
