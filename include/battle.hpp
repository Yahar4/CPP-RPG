#pragma once

#include <iostream>
#include "character.hpp"

class Battle {
private:
    static void log(const std::string& msg);
    static void takeTurn(Character& c, Character& target);
public:
    static Character* fight(Character& a, Character& b);
};

