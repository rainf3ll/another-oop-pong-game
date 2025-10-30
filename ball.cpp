#include "ball.h"

Ball::Ball(const unsigned int startX, const unsigned int startY, Game& owner) 
    : x(startX), y(startY), startX(startX), startY(startY), owner(owner) {};

Ball::~Ball() = default;

void Ball::move() {
    int collision = owner.collision();
    switch(collision) {
        case 4:
            // A player scored
            restartPos();
            break;
        case 2:
            // Ball bounces off of player
            (direction == UP_RIGHT || direction == DOWN_LEFT)
                ? direction = static_cast<Directions>(direction + 1)
                : direction = static_cast<Directions>(direction - 1);
            break;
        case 1: 
            // Ball bounces off of wall
            (direction == UP_LEFT || direction == DOWN_RIGHT)
                ? direction = static_cast<Directions>((direction + 1) % 4)
                : (direction == UP_RIGHT) ? direction = DOWN_RIGHT : direction = UP_LEFT;
            break;
        case 0: break;
        default: break;
    }

    switch(direction) {
        case UP_RIGHT:
            x++;
            y--;
            break;
        case UP_LEFT:
            x--;
            y--;
            break;
        case DOWN_RIGHT:
            x++;
            y++;
            break;
        case DOWN_LEFT:
            x--;
            y++;
            break;
        default: break;
    }
}

void Ball::paint() {
    wattron(owner.getWindow(), COLOR_PAIR(2));
    for(int i = 0; i < size-1; i++) {
        for(int j = 0; j < size; j++) {
            mvwaddch(owner.getWindow(), i+y, j+x, ' ');
        }
    }
    wattroff(owner.getWindow(), COLOR_PAIR(2));
}

void Ball::restartPos() {
    x = startX;
    y = startY-5+rand()%10;
    direction = static_cast<Directions>((direction + 2) % 4); // flip direction ball begins going in
}

Directions Ball::getDirection() {
    return direction;
}

unsigned int Ball::getX() {
    return x;
}

unsigned int Ball::getY() {
    return y;
}
