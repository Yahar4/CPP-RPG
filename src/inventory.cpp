#include "../include/inventory.hpp"
#include "../include/exceptions.hpp"

Inventory::Inventory(size_t cap) : capacity(cap) {}

Inventory& Inventory::operator+=(std::unique_ptr<Item> item) {
    if (items.size() >= capacity)
        throw InventoryFullException();
    items.push_back(std::move(item));
    return *this;
}
