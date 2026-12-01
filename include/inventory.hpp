#pragma once

#include "item.hpp"
#include <vector>
#include <memory>
#include <ostream>

class Inventory {
    std::vector<std::unique_ptr<Item>> items;
    size_t capacity;
public:
    explicit Inventory(size_t cap = 8);

    Inventory& operator+=(std::unique_ptr<Item> item);
    Item&       operator[](size_t i);
    const Item&       operator[](size_t i) const;
    std::unique_ptr<Item> takeAt(size_t i);

    size_t getSize()     const { return items.size(); }
    size_t getCapacity() const { return capacity; }
    bool   isEmpty()    const { return items.empty(); }

    friend std::ostream& operator<<(std::ostream& os, const Inventory& inv);
};
