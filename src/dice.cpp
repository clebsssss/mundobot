#include "Dice.hpp"
#include <random>
#include <stdexcept>

int roll_dice(int faces) {
    if (faces < 1) {
        throw std::invalid_argument("O dado precisa ter pelo menos uma face.");
    }

    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<> distribution(1, faces);

    return distribution(gen);
}