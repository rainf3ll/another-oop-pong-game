#ifndef BALL_H
#define BALL_H

#include <ncurses.h>
#include <cstdlib>
#include "game.h"

enum Directions {
    UP_RIGHT = 0,
    UP_LEFT = 1,
    DOWN_LEFT = 2,
    DOWN_RIGHT = 3
};

class Ball {
public:
    Ball(unsigned int startX, unsigned int startY, Game& owner);
    ~Ball();
    void move();
    void paint();
    void restartPos();
    [[nodiscard]] Directions getDirection();
    [[nodiscard]] unsigned int getX();
    [[nodiscard]] unsigned int getY();
private:
    Game& owner;
    const unsigned int startX;
    const unsigned int startY;
    const unsigned int size = 2;
    unsigned int x;
    unsigned int y;
    Directions direction = UP_RIGHT;
};

#endif // BALL_H
