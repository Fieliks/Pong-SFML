#pragma once
#include <SFML/Graphics.hpp>

class Paddle {
public:
    sf::RectangleShape shape;
    float speed;

    Paddle(float x, float y);
    void update(bool isPlayerOne);
    void draw(sf::RenderWindow& window);
};