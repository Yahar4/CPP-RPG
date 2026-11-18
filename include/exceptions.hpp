#pragma once

#include <stdexcept>
#include <string>

class GameException : public std::runtime_error {
public:
    explicit GameException(const std::string &msg) : std::runtime_error(msg) {}
};

class NotEnoughManaException : public GameException {
private:
    int needed;
    int available;

public:
    NotEnoughManaException(int n, int a) 
        : GameException("Недостаточно маны: необходимо" + std::to_string(needed) + " доступно: " + std::to_string(available)), 
        needed(n), available(a) {}

    int getNeeded() const noexcept {
        return needed;
    }
    int getAvailable() const noexcept {
        return available;
    }
};

class InventoryFullException : public GameException {
public:
    InventoryFullException() : GameException("Инвентарь заполнен") {}
};

class DeadCharacterException : public GameException {
private:
    std::string name;

public:
    DeadCharacterException(std::string n) : GameException("Персонаж: " + name + " мертв"), name(n) {}

    const std::string& getName() const noexcept {
        return name;
    }
};

class InvalidIndexException : public GameException {
private: 
    size_t index;

public:
    InvalidIndexException(size_t idx) : GameException("Неправильный индекс: " + std::to_string(index)), index(idx){}  

    size_t getIndex() const noexcept {
        return index;
    }
};
