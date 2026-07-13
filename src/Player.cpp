#include "Player.h"
#include <iostream>


Player::Player()
{

    x = 0;
    y = 0;
    z = 0;

    speed = 5.0f;

}



void Player::update(float dt)
{

    x += speed * dt;

}



void Player::draw()
{

    std::cout 
    << "Joueur position : "
    << x << std::endl;

}