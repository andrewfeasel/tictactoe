#include "tictactoe.h"

static void Game_print(struct Game *game) {
	system("clear");
	puts("Tic-Tac-Toe");
	puts("------------");
	for(int i = 0; i < 3; i++) {
		printf("[%c] [%c] [%c]\n", game->board[i][0], game->board[i][1], game->board[i][2]);
	}
	puts("------------");
	puts("\nControls: The keys 0-8\n");
}

static void Game_set_board(struct Game *game, char board[3][3]) {
	memcpy(game->board, board, sizeof(char[3][3]));
}

static bool is_winner(struct Game *game, char player) {
	bool result = false;

	for(int i = 0; i < 3; i++) {
		if((
			// horizontal test
      game->board[i][0] == player &&
			game->board[i][1] == player &&
			game->board[i][2] == player
		) || (
			// vertical test
			game->board[0][i] == player &&
			game->board[1][i] == player &&
			game->board[2][i] == player
		)) {
			result = true;
			break;
		}
	}

	// diagonal test
	if((
		game->board[0][0] == player &&
		game->board[1][1] == player &&
		game->board[2][2] == player
	) || (
		game->board[0][2] == player &&
		game->board[1][1] == player &&
		game->board[2][0] == player
	)) {
		result = true;
	}
	return result;
}

static bool catsgame(struct Game *game) {
	return strchr((char*)game->board, ' ') == NULL;
}

void Game_play(struct Game *game) {
	bool running = true;
	do {
		Game_print(game);

		char input = getc(stdin) - '0';
		char *linear_board = (char*)game->board;

		if(linear_board[input] == ' ') {
			linear_board[input] = game->turn;

			if(catsgame(game)) {
				Game_print(game);
				puts("Cat's Game!");

				running = false;
			} else if(is_winner(game, game->turn)) {
				Game_print(game);
				printf("%c wins!\n", game->turn);

				running = false;
			}

			game->turn = game->turn == 'X' ? 'O' : 'X';
		} else {
			continue;
		}
	} while(running);
};

struct Game Game_new() {
	struct Game game;
	Game_set_board(&game, (char[3][3]){
		{' ', ' ', ' '},
		{' ', ' ', ' '},
		{' ', ' ', ' '}
	});
	game.turn = 'X';
	return game;
}