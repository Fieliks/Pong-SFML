#include "ball.h"
#include "paddle.h"
#include <cstdlib>

Ball::Ball(float size) {
    sizes[0] = 15.0f;
    sizes[1] = 10.0f;
    sizes[2] = 5.0f;

    // Use the size parameter to initialize the ball with the first array element
    shape.setRadius(sizes[0]);
    shape.setPosition(400, 300);
    shape.setFillColor(sf::Color::White);

    velocity.x = 5.0f;
    velocity.y = 3.0f;
    isActive = false;
}

void Ball::update(Paddle& paddle1, Paddle& paddle2, int& player1Score, int& player2Score, bool& shouldSpawnBall) {
    if (!isActive) return;

    shape.move(velocity);

    // Top and bottom walls 
    if (shape.getPosition().y <= 0) {
        shape.setPosition(shape.getPosition().x, 0);
        velocity.y = -velocity.y;
    }
    if (shape.getPosition().y + shape.getRadius() * 2 >= 600) {
        shape.setPosition(shape.getPosition().x, 600 - shape.getRadius() * 2);
        velocity.y = -velocity.y;
    }

    if (shape.getGlobalBounds().intersects(paddle1.shape.getGlobalBounds())) {
        shape.setPosition(paddle1.shape.getPosition().x + 20, shape.getPosition().y);
        velocity.x = -velocity.x;
    }

    if (shape.getGlobalBounds().intersects(paddle2.shape.getGlobalBounds())) {
        shape.setPosition(paddle2.shape.getPosition().x - shape.getRadius() * 2, shape.getPosition().y);
        velocity.x = -velocity.x;
    }

    if (shape.getPosition().x < 0) {
        player2Score++;

        // Find the current size in the array and use the next one
        float currentRadius = shape.getRadius();
        float nextSize = sizes[0]; // Default to first size

        // Find the current size in the array and get the next one
        for (int i = 0; i < 2; i++) { // Only check first 2 since we need the next one
            if (std::abs(currentRadius - sizes[i]) < 0.1f) {
                nextSize = sizes[i + 1];
                break;
            }
        }

        shape.setRadius(nextSize);
        shouldSpawnBall = true;
        reset();
    }

    if (shape.getPosition().x > 800) {
        player1Score++;

        // Find the current size in the array and use the next one
        float currentRadius = shape.getRadius();
        float nextSize = sizes[0]; // Default to first size

        // Find the current size in the array and get the next one
        for (int i = 0; i < 2; i++) { // Only check first 2 since we need the next one
            if (std::abs(currentRadius - sizes[i]) < 0.1f) {
                nextSize = sizes[i + 1];
                break;
            }
        }

        shape.setRadius(nextSize);
        shouldSpawnBall = true;
        reset();
    }
}

void Ball::reset() {
    shape.setPosition(400, 300);
    velocity.x = (rand() % 2 == 0) ? 5.0f : -5.0f;
    velocity.y = (rand() % 2 == 0) ? 3.0f : -3.0f;
}

void Ball::activate() {
    isActive = true;
    reset();
}

void Ball::draw(sf::RenderWindow& window) {
    if (isActive) {
        window.draw(shape);
    }
}