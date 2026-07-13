#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Ball.h"
#include "Camera.h"
#include "Stadium.h"
#include "Server.h"






class Game
{

public:

    Game();

    void run();

    void update(float dt);

    void render();


private:

    Player player;

    Ball ball;

    Camera camera;

    Stadium stadium;
Server server;
};

#endif