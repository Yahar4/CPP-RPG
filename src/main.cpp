#include "iostream"

#include "../include/item.hpp"
#include <memory>

int main() {
    std::vector<std::unique_ptr<Item>> items;

    items.push_back(std::make_unique<Weapon>("Iron Sword", 100, 25));
    items.push_back(std::make_unique<Armor>("Leather west", 100, 8));

    for (const auto& it: items) {
        std::cout << *it << "\n";
    }

    return 0;
}
