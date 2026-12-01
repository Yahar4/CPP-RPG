#pragma once

#include "character.hpp"

class Warrior : public Character {
public:
    Warrior(std::string name);
    std::string getClassName()   const override;
    int         getSpecialCost() const override;
    int         specialAttack(Character& target) override;
};

class Mage : public Character {
public:
    Mage(std::string name);
    std::string getClassName()   const override;
    int         getSpecialCost() const override;
    int         specialAttack(Character& target) override;
};

class Rogue: public Character {
public:
    Rogue(std::string name);
    std::string getClassName()   const override;
    int         getSpecialCost() const override;
    int         specialAttack(Character& target) override;
};
