#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paddle.h"
#include "ball.h"

class Game {
private:
    sf::RenderWindow window;
    Paddle paddle1, paddle2;
    std::vector<Ball> balls; 
    int player1Score;
    int player2Score;
    sf::Text scoreText;
    sf::Font font;
    int maxBalls = 5;  

public:
    Game();
    void run();

private:
    void handleEvents();
    void update();
    void render();
    void spawnBall();
    void removeInactiveBalls(); 
};