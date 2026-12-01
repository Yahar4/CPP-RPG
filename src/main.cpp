#include "../include/classes.hpp"
#include "../include/battle.hpp"
#include <iostream>
#include <memory>

int main() {
    try {
        auto hero  = std::make_unique<Warrior>("Conan");
        auto enemy = std::make_unique<Mage>("Merlin");

        *hero  += std::make_unique<Weapon>("Iron Sword",  100, 15);
        *hero  += std::make_unique<Armor> ("Leather Vest", 80,  8);
        *hero  += std::make_unique<Potion>("HP Potion",    30, 50);

        *enemy += std::make_unique<Weapon>("Oak Staff", 60, 10);
        *enemy += std::make_unique<Potion>("Mana Potion", 40, 30);

        hero->equipFromInventory(0);
        hero->equipFromInventory(0);

        printFullStats(*hero);
        std::cout << '\n';
        printFullStats(*enemy);

        Character* winner = Battle::fight(*hero, *enemy);

        std::cout << "\n=== WINNER ===\n";
        printFullStats(*winner);

    } catch (const std::exception& e) {
        std::cerr << "\n[FATAL] " << e.what() << '\n';
        return 1;
    }
    return 0;
}
