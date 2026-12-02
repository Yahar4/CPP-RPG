#include "../include/inventory.hpp"
#include "../include/exceptions.hpp"

Inventory::Inventory(size_t cap) : capacity(cap) {}

Inventory& Inventory::operator+=(std::unique_ptr<Item> item) {
    if (items.size() >= capacity) {
        throw InventoryFullException();
    }

    items.push_back(std::move(item));
    return *this;
}

Item& Inventory::operator[](size_t i) {
    if (i >= items.size()) {
        throw InvalidIndexException(i);
    }

    return *items[i];
}

const Item& Inventory::operator[](size_t i) const {
    if (i >= items.size()) {
        throw InvalidIndexException(i);
    }

    return *items[i];
}

std::unique_ptr<Item> Inventory::takeAt(size_t i) {
    if (i >= items.size()) {
        throw InvalidIndexException(i);
    }

    auto ptr = std::move(items[i]);
    items.erase(items.begin() + i);
    return ptr;
}

std::ostream& operator<<(std::ostream& os, const Inventory& inv) {
    if (inv.items.empty()) {
        os << " (empty)\n";
        return os;
    }

    for (size_t i = 0; i < inv.items.size(); i++) {
        os << " [" << i << "]" << *inv.items[i] << "\n";
    }

    return os;
}
