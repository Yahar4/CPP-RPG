#include "iostream"

#include "../include/inventory.hpp"
#include <memory>

int main() {
    Inventory inv(8);

    inv += std::make_unique<Weapon>("Iron Sword", 100, 25);
    inv += std::make_unique<Armor>("Leather Vest",  80,  8);

    std::cout << inv;

    return 0;
}
