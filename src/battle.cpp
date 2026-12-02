#include <iostream>
#include "../include/battle.hpp"
#include "../include/utils.hpp"
#include "../include/exceptions.hpp"

void Battle::log(const std::string& msg) {
    std::cout << " >>" << msg << "\n";
}

void Battle::takeTurn(Character& c, Character& target) {
    bool hasMana = c.getMana() >= c.getSpecialCost();
    bool wantSpecial = randInt(0, 99) < 50;

    if (hasMana && wantSpecial) {
        try {
            int dmg = c.specialAttack(target);
            log(c.getName() + " uses special attack -> " + std::to_string(dmg) + " dmg");
        } catch (const NotEnoughManaException& e) {
            log("Not enough mana (" + std::to_string(e.getAvailable())
                + "/" + std::to_string(e.getNeeded()) + ")");

            int dmg = c.basicAttack(target);
            log(c.getName() + " basic attack -> " + std::to_string(dmg));
        }
    } else {
        int dmg = c.basicAttack(target);
        log(c.getName() + " attacks -> " + std::to_string(dmg));
    }

    if (c.getHp() < c.getMaxHp() / 3
        && !c.getInventory().isEmpty()
        && randInt(0, 99) < 40)
    {
        for (size_t i = 0; i < c.getInventory().getSize(); ++i) {
            if (dynamic_cast<Potion*>(&c.getInventory()[i])) {
                int before = c.getHp();
                c.usePotion(i);
                log(c.getName() + " drinks potion, heals "
                    + std::to_string(c.getHp() - before) + " HP");
                break;
            }
        }
    }
}

Character* Battle::fight(Character& a, Character& b) {
    if (!a.isAlive()) throw DeadCharacterException(a.getName());
    if (!b.isAlive()) throw DeadCharacterException(b.getName());
    if (&a == &b)     throw GameException("Cannot fight yourself");

    std::cout << "\n=== BATTLE: " << a.getName()
              << " vs " << b.getName() << " ===\n";
    std::cout << "  " << a << '\n' << "  " << b << "\n\n";

    Character* cur = &a;
    Character* opp = &b;
    int round = 1;

    while (a.isAlive() && b.isAlive() && round <= 100) {
        std::cout << "Round " << round++ << ":\n";
        try {
            takeTurn(*cur, *opp);
        } catch (const GameException& e) {
            log(std::string("Turn skipped: ") + e.what());
        }
        std::swap(cur, opp);
    }

    Character* winner = a.isAlive() ? &a : &b;
    Character* loser  = a.isAlive() ? &b : &a;

    std::cout << "\n*** " << winner->getName() << " wins! ***\n";

    winner->gainExp(loser->getLevel() * 50);

    return winner;
}
