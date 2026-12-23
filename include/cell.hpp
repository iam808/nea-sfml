#pragma once
#include <SFML/System/Vector2.hpp>

struct Cell {
    sf::Vector2f pos{ 0.0f, 0.0f };
    sf::Vector2f vel{ 0.0f, 0.0f };
    float radius = 8.0f;
    float angle = 0.0f;
    float energy = 100.0f;
    int brain_index = 0;
};