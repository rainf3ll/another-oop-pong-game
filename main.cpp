#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <cstdio>
#include "game.h"

int main() {
    if(!initscr()) {
        fprintf(stderr,"ERR: initscr");
        return 1;
    }
    noecho();
    cbreak();
    nodelay(stdscr, true);
    curs_set(0);

    start_color();
    init_pair(1, COLOR_BLACK, COLOR_BLACK); // BACKGROUND
    init_pair(2, COLOR_WHITE, COLOR_WHITE); // BALL
    init_pair(3, COLOR_RED, COLOR_RED); // PLAYER_LEFT
    init_pair(4, COLOR_BLUE, COLOR_BLUE); // PLAYER_RIGHT

    clear();
    refresh();

    Game* game = new Game(80, 20); 
    game->start();
    endwin();
    delete game;
    return 0;
}
