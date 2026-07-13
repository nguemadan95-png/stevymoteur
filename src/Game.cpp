#include "Game.h"
#include <iostream>
#include <chrono>

Game::Game()
{
    std::cout << "Chargement de STV FOOTBALL..." << std::endl;

    server.start();
}

void Game::run()
{
    bool running = true;

    while (running)
    {
        float dt = 0.016f;

        update(dt);

        render();
    }
}

void Game::update(float dt)
{
    player.update(dt);

    ball.update(dt);

    camera.update(player);

    server.sendMessage(
        "PLAYER_X:" + std::to_string(player.x)
    );
}

void Game::render()
{
    stadium.draw();

    player.draw();

    ball.draw();
}