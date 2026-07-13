#ifndef PLAYER_H
#define PLAYER_H


class Player
{

public:

    Player();


    void update(float dt);

    void draw();


    float x;
    float y;
    float z;


private:

    float speed;

};


#endif