#pragma once

#include <ostream>
#include <string>

class Item {
protected:
    std::string name;
    int value;
public:
    Item(std::string n, int v) : name(n), value(v) {}
    virtual ~Item() = default;
    const std::string& getName() const { return name; }
    int getValue() const { return value; }
    virtual std::string describe() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Item& it) {
        return os << it.describe();
    }
};

class Weapon : public Item {
private:
    int damage;
public:
    Weapon(std::string n, int v, int d) : Item(n, v), damage(d) {}
    int getDamage() const { return damage; }

    std::string describe() const override {
        return "[Weapon] - " + name + " [Damage] - " + std::to_string(damage);
    }
};

class Armor: public Item {
private:
    int defense;
public:
    Armor(std::string n, int v, int d) : Item(n, v), defense(d) {}
    int getDefense() const { return defense; }

    std::string describe() const override {
        return "[Armor] - " + name + " [Defense] - " + std::to_string(defense);
    }
};

class Potion: public Item {
private:
    int healing;
public:
    Potion(std::string n, int v, int h) : Item(n, v), healing(h) {}
    int getHealing() const { return healing; }

    std::string describe() const override {
        return "[Potion] - " + name + " [Healing] - " + std::to_string(healing);
    }
};
