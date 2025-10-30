#include "player.h"
#include "game.h"

// Acceptable values are either 0 or owner.getWidth()
Player::Player(const unsigned int x, const unsigned int color, Game& owner) 
    : x(x), color(color), owner(owner) {};

Player::~Player() = default;

void Player::move(const bool moveDown) {
    if(moveDown && y <= owner.getHeight() - height) {
        y+=2;
        return;
    }
    if(y > 0) {
        y-=2;
    }
}

void Player::autoMove() {
    if(dir) {
        if(y == 0) {
            dir = !dir;
            y++;
            return;
        }
        y--;
        return;
    }
    if(y == owner.getHeight() - height) {
        dir = !dir;
        y--;
        return;
    }
    y++;
}

void Player::paint() {
    wattron(owner.getWindow(), COLOR_PAIR(color));
    for(int i = 0; i < height; i++) {
        mvwaddch(owner.getWindow(), i+y, x, ' ');
    }
    wattroff(owner.getWindow(), COLOR_PAIR(color));
}

void Player::setScore(unsigned int newScore) {
    score = newScore;
}

unsigned int Player::getScore() {
    return score;
}

unsigned int Player::getY() {
    return y;
}

unsigned int Player::getHeight() {
    return height;
}
