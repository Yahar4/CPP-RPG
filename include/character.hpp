#pragma once

#include <string>
#include "inventory.hpp"

class Battle;

class Character {
protected:
    std::string name;
    int hp, maxHp;
    int mana, maxMana;
    int baseAtk, baseDef;
    int level = 1;
    int exp = 0;
    Inventory inventory;
    std::unique_ptr<Weapon> weapon;
    std::unique_ptr<Armor> armor;
public:
    Character(std::string name, int hp, int mana, int atk, int def, size_t invCap = 8);
    virtual ~Character() = default;

    const std::string& getName()  const { return name; }
    int  getHp()     const { return hp; }
    int  getMaxHp()  const { return maxHp; }
    int  getMana()   const { return mana; }
    int  getMaxMana()const { return maxMana; }
    int  getLevel()  const { return level; }
    int  getAttack() const { return baseAtk + (weapon ? weapon->getDamage() : 0); }
    int  getDefense()const { return baseDef + (armor  ? armor->getDefense() : 0); }
    bool isAlive()   const { return hp > 0; }

    Inventory& getInventory() { return inventory; }
    const Inventory& getInventory() const { return inventory; }

    virtual std::string getClassName()   const = 0;
    virtual int         getSpecialCost() const = 0;
    virtual int         specialAttack(Character& target) = 0;

    int  basicAttack(Character& target);
    void takeDamage(int dmg) { hp = (hp - dmg > 0) ? hp - dmg : 0; }
    void heal(int amount)    { hp = (hp + amount < maxHp) ? hp + amount : maxHp; }
    void spendMana(int cost);

    void gainExp(int amount);

    void equipFromInventory(size_t idx);
    void usePotion(size_t idx);

    Character& operator+=(std::unique_ptr<Item> item);
    Character& operator-=(int dmg);
    bool operator==(const Character& other) const;
    bool operator< (const Character& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Character& c);
    friend class Battle;
    friend void printFullStats(const Character& c);
};

void printFullStats(const Character& c);


