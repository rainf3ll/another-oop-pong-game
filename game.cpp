#include "game.h"
#include "player.h"
#include "ball.h"

Game::Game(const unsigned int width, const unsigned int height) : width(width), height(height) {
    ball = new Ball(width/2, height/2, *this);
    playerLeft = new Player(0, 3, *this);
    playerRight = new Player(width-1, 4, *this);
    gameWindow = newwin(height, width, 1, 0);
}

Game::~Game() {
    delete ball;
    delete playerLeft;
    delete playerRight;
    delwin(gameWindow);
}

unsigned int Game::getHeight() const {
    return height;
}

unsigned int Game::getWidth() const {
    return width;
}

WINDOW*& Game::getWindow() {
    return gameWindow;
}

// Returns 0 in the event of no collision.
// Returns 1 if bounced off bottom/top walls.
// Returns 2 if bounced off of any player.
// Returns 4 if scored against a player.
int Game::collision() {
    unsigned int ballX = ball->getX();
    unsigned int ballY = ball->getY();
    unsigned int playerLeftY = playerLeft->getY();
    unsigned int playerRightY = playerRight->getY();
    unsigned int playerHeight = playerLeft->getHeight();

    // Ceiling/floor
    if(ballY <= 0 || ballY >= height-2) {
        return 1;
    }

    // Scored
    if(ballX <= 0) {
        playerRight->setScore(playerRight->getScore()+1);
        return 4;
    }

    if(ballX >= width-2) {
        playerLeft->setScore(playerLeft->getScore()+1);
        return 4;
    }

    // Collided with player
    if(ballX <= 1 && ballY >= playerLeftY && ballY <= playerLeftY+playerHeight) {
        return 2;
    }

    if(ballX >= width-3 && ballY >= playerRightY && ballY <= playerRightY+playerHeight) {
        return 2;
    }

    // No collision
    return 0;
}

void Game::paintBg() {
    wattron(gameWindow, COLOR_PAIR(1));
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            mvwaddch(gameWindow, i, j, ' ');
        }
    }
    wattroff(gameWindow, COLOR_PAIR(1));
}

void Game::paintGame() {
    werase(gameWindow);
    paintBg();
    playerLeft->paint();
    playerRight->paint();
    ball->paint();
    wrefresh(gameWindow);
    for(int i = 0; i < width; i++) {
        mvaddch(0, i, '=');
        mvaddch(height+1, i, '=');
    }
    mvprintw(height+2, 0, "Object Oriented Pong by rainf3ll || Movement - RED=W/S");
    mvprintw(height+3, 0, "PLAYER %d - %d BOT", playerLeft->getScore(), playerRight->getScore());
    refresh();
}

void Game::start() {
    while(true) {
        paintGame();
        ball->move();
        int c;
        if((c = getch()) != ERR) {
            switch(c) {
                case 119:
                case 879:
                    playerLeft->move(false);
                    break;
                case 115:
                case 835:
                    playerLeft->move(true);
                    break;
                default: break;
            }
        }
        playerRight->autoMove();
        napms(timeDelay);
    }
}
