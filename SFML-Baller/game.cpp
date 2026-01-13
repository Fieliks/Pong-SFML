#include "game.h"
#include <sstream>

Game::Game() :
    window(sf::VideoMode(800, 600), "Simple Pong"),
    paddle1(50, 250),
    paddle2(730, 250)
{
    window.setFramerateLimit(60);

    player1Score = 0;
    player2Score = 0;

    // Spawn initial ball
    spawnBall();

    font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(350, 10);
    updateScoreText();
}

void Game::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();

        // Optional: Add spacebar to spawn a ball manually for testing
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
            if (balls.size() < maxBalls) {
                spawnBall();
            }
        }
    }
}

void Game::update() {
    paddle1.update(true);
    paddle2.update(false);

    bool shouldSpawnBall = false;

    // Update all active balls
    for (auto& ball : balls) {
        ball.update(paddle1, paddle2, player1Score, player2Score, shouldSpawnBall);
    }

    // Spawn a new ball if needed and we haven't reached the max
    if (shouldSpawnBall && balls.size() < maxBalls) {
        spawnBall();
    }

    // Remove inactive balls (those that scored)
    removeInactiveBalls();

    updateScoreText();
}

void Game::render() {
    window.clear(sf::Color::Black);

    // Draw center line
    sf::RectangleShape line(sf::Vector2f(2, 600));
    line.setPosition(400, 0);
    line.setFillColor(sf::Color::White);
    window.draw(line);

    // Draw paddles
    paddle1.draw(window);
    paddle2.draw(window);

    // Draw all active balls
    for (auto& ball : balls) {
        ball.draw(window);
    }

    // Draw score
    window.draw(scoreText);

    // Optional: Draw ball count
    sf::Text ballCountText;
    ballCountText.setFont(font);
    ballCountText.setCharacterSize(18);
    ballCountText.setFillColor(sf::Color::White);
    ballCountText.setPosition(10, 10);
    ballCountText.setString("Balls: " + std::to_string(balls.size()) + "/" + std::to_string(maxBalls));
    window.draw(ballCountText);

    window.display();
}

void Game::spawnBall() {
    balls.push_back(Ball());  // Spawn a new ball with random size
}

void Game::removeInactiveBalls() {
    // Remove balls that are marked as inactive
    balls.erase(
        std::remove_if(balls.begin(), balls.end(),
            [](const Ball& ball) { return !ball.isActive; }),
        balls.end()
    );
}

void Game::updateScoreText() {
    std::stringstream ss;
    ss << player1Score << " - " << player2Score;
    scoreText.setString(ss.str());

    // Center the score text
    sf::FloatRect textBounds = scoreText.getLocalBounds();
    scoreText.setOrigin(textBounds.width / 2, 0);
    scoreText.setPosition(400, 10);
}