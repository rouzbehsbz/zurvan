#pragma once

#include <span>
#include <vector>

namespace zurvan {
    class IColumn {
    public:
        virtual ~IColumn() = default;
        virtual void resize(std::size_t size) = 0;
        virtual void remove(std::size_t row) = 0;
        virtual void copy(std::size_t source_row, std::size_t target_row, IColumn& target) = 0;
    };

    template <typename T>
    class Column: public IColumn {
    private:
        std::vector<T> data;

    public:
        void set(std::size_t row, T value);
        T* get(std::size_t row);

        void resize(std::size_t size) override;
        void remove(std::size_t row) override;
        void copy(std::size_t source_row, std::size_t target_row, IColumn& target) override;
        std::span<T> view();
    };
}
