#include "paddle.h"
#include <SFML/Window/Keyboard.hpp>

Paddle::Paddle(float x, float y) {
    shape.setSize(sf::Vector2f(20, 100));
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::White);
    speed = 5.0f;
}

void Paddle::update(bool isPlayerOne) {
    if (isPlayerOne) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            shape.move(0, -speed);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            shape.move(0, speed);
    }
    else {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            shape.move(0, -speed);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            shape.move(0, speed);
    }

    if (shape.getPosition().y < 0)
        shape.setPosition(shape.getPosition().x, 0);
    if (shape.getPosition().y + 100 > 600)
        shape.setPosition(shape.getPosition().x, 500);
}

void Paddle::draw(sf::RenderWindow& window) {
    window.draw(shape);
}