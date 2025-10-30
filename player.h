#ifndef PLAYER_H
#define PLAYER_H

#include <ncurses.h>

class Game;

class Player {
public:
    Player(unsigned int x, unsigned int color, Game& owner);
    ~Player();
    void move(bool moveDown);
    void autoMove();
    void paint();
    void setScore(unsigned int newScore);
    [[nodiscard]] unsigned int getScore();
    [[nodiscard]] unsigned int getY();
    [[nodiscard]] unsigned int getHeight();
private:
    Game& owner;
    const unsigned int x;
    const unsigned int color;
    const unsigned int height = 5;
    unsigned int y = 0;
    unsigned int score = 0;
    bool dir = true; // true = up
};

#endif // PLAYER_H
