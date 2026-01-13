#pragma once
#include <SFML/Graphics.hpp>
#include "paddle.h" 

class Ball {
public:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float sizes[3];
    bool isActive;

    Ball(float size);
    void update(Paddle& paddle1, Paddle& paddle2, int& player1Score, int& player2Score, bool& shouldSpawnBall);
    void draw(sf::RenderWindow& window);
    void reset();
    void activate();
};