#include "../include/classes.hpp"
#include "../include/utils.hpp"

Warrior::Warrior(std::string name) : Character(std::move(name), 150, 30, 18, 12) {}

std::string Warrior::getClassName()   const { return "Warrior"; }
int Warrior::getSpecialCost() const { return 10; }

int Warrior::specialAttack(Character& target) {
    spendMana(getSpecialCost());

    int dmg = getAttack() * 2 + randInt(0, 5);
    target.takeDamage(dmg);

    return dmg;
}

Mage::Mage(std::string name) : Character(std::move(name), 150, 30, 18, 12) {}

std::string Mage::getClassName()   const { return "Mage"; }
int Mage::getSpecialCost() const { return 10; }

int Mage::specialAttack(Character& target) {
    spendMana(getSpecialCost());

    int dmg = getAttack() * 2 + randInt(0, 5);
    target.takeDamage(dmg);

    return dmg;
}

Rogue::Rogue(std::string name) : Character(std::move(name), 150, 30, 18, 12) {}

std::string Rogue::getClassName()   const { return "Rogue"; }
int Rogue::getSpecialCost() const { return 10; }

int Rogue::specialAttack(Character& target) {
    spendMana(getSpecialCost());

    int dmg = getAttack() * 2 + randInt(0, 5);
    target.takeDamage(dmg);

    return dmg;
}

