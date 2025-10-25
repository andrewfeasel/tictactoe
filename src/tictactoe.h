#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct Game {
    char board[3][3];
    char turn;
};

void Game_play(struct Game *game);
struct Game *Game_new(void);