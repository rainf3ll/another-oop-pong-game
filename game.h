#ifndef GAME_H
#define GAME_H

#include <ncurses.h>
#include <unistd.h>

class Ball;
class Player;

class Game {
public:
    Game(unsigned int width, unsigned int height);
    ~Game();
    [[nodiscard]] unsigned int getHeight() const;
    [[nodiscard]] unsigned int getWidth() const;
    [[nodiscard]] WINDOW*& getWindow();
    [[nodiscard]] int collision();
    void start();
private:
    const unsigned int width;
    const unsigned int height;
    const int timeDelay = 40;
    WINDOW* gameWindow;
    Ball* ball;
    Player* playerLeft;
    Player* playerRight;
    void paintBg();
    void paintGame();
};

#endif // GAME
