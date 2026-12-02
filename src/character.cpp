#include "../include/character.hpp"
#include "../include/exceptions.hpp"
#include "../include/utils.hpp"
#include "iostream"

Character::Character(std::string name, int hp, int mana, int atk, int def, size_t invCap)
    : name(name), hp(hp), maxHp(hp),
      mana(mana), maxMana(mana),
      baseAtk(atk), baseDef(def), inventory(invCap)
{
    if (hp <= 0 || mana < 0 || atk < 0 || def < 0)
        throw GameException("Invalid character stats");
}

int Character::basicAttack(Character& target) {
    if (target.getHp() <= 0) {
        throw DeadCharacterException(target.getName());
    } 

    int damage = getAttack() - target.getDefense() / 2 + randInt(-2,2);
    if (damage < 1) {
        damage = 1;
    }

    target.takeDamage(damage);

    return damage;
}

void Character::spendMana(int cost) {
    if (mana < cost) {
        throw NotEnoughManaException(cost, mana);
    }

    mana -= cost;
}

void Character::gainExp(int amount) {
    exp += amount;

    while (exp >= level * 100) {
        exp -= level * 100;
        level++;
        maxHp += 20;  hp = maxHp;
        maxMana += 10; mana = maxMana;
        baseAtk += 3;
        baseDef += 2;
    }
}

void Character::equipFromInventory(size_t idx) {
    if (idx >= inventory.getSize()) {
        throw InvalidIndexException(idx);
    }

    Weapon* w = dynamic_cast<Weapon*>(&inventory[idx]);
    Armor* a = dynamic_cast<Armor*>(&inventory[idx]);

    if (!w && !a) {
        throw GameException("Cannot equip: " + inventory[idx].getName());
    }

    auto item = inventory.takeAt(idx);

    if (w != nullptr) {
        if (weapon) inventory += std::move(weapon);
        weapon.reset(static_cast<Weapon*>(item.release()));
    } else {
        if (armor) inventory += std::move(armor);
        armor.reset(static_cast<Armor*>(item.release()));
    }
}

void Character::usePotion(size_t idx) {
    if (idx >= inventory.getSize()) {
        throw InvalidIndexException(idx);
    }

    if (dynamic_cast<Potion*>(&inventory[idx]) == nullptr)
        throw GameException("Not a potion: " + inventory[idx].getName());

    auto item = inventory.takeAt(idx);
    auto* potion = static_cast<Potion*>(item.get());

    heal(potion->getHealing());
}

Character& Character::operator+=(std::unique_ptr<Item> item) {
    inventory += std::move(item);

    return *this;
}

Character& Character::operator-=(int dmg) {
    takeDamage(dmg);

    return *this;
}

bool Character::operator==(const Character& o) const {
    return name == o.name && getClassName() == o.getClassName();
}

bool Character::operator<(const Character& o) const {
    if (level != o.level) {
        return level < o.level;
    }

    return hp < o.hp;
}

std::ostream& operator<<(std::ostream& os, const Character& c) {
    os << c.getClassName() << " " << c.name
       << " [Lv" << c.level << "]"
       << " HP:" << c.hp << "/" << c.maxHp
       << " MP:" << c.mana << "/" << c.maxMana
       << " ATK:" << c.getAttack()
       << " DEF:" << c.getDefense();
    return os;
}

void printFullStats(const Character& c) {
    std::cout << c << '\n';
    std::cout << "  Weapon: ";
    if (c.weapon) std::cout << *c.weapon; else std::cout << "none";
    std::cout << "\n  Armor: ";
    if (c.armor)  std::cout << *c.armor;  else std::cout << "none";
    std::cout << "\n  Inventory (" << c.inventory.getSize()
              << "/" << c.inventory.getCapacity() << "):\n"
              << c.inventory;
}
