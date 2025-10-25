#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

struct Game {
	char board[3][3];
	char turn;
};

struct Game Game_new(void);
void Game_play(struct Game *game);
