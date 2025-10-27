#include "tictactoe.h"
#include "load_assets.h"

struct Game {
	char board[3][3];
	char turn;
};

static void Game_print(char *format, struct Game *game) {
	system("clear");
	puts("Tic Tac Toe");
	printf(format,
			game->board[0][0], game->board[0][1], game->board[0][2],
			game->board[1][0], game->board[1][1], game->board[1][2],
			game->board[2][0], game->board[2][1], game->board[2][2]
	);
	fflush(stdout);
	puts("\n\nControls: the keys 0-8\n");
	printf("%c's turn: ", game->turn);
	fflush(stdout);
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
void Game_set_board(struct Game *game, char board[3][3]) {
	memcpy(game->board, board, sizeof(char[3][3]));
}

static void Game_play(struct Game *game) {
	char *format = read_file_data("./assets/format.txt");
	bool running = true;
	do {
		Game_print(format, game);
		char input = getc(stdin) - '0';
		if(input < 0 || input > 8) {
			continue;
		}

		char *linear_board = (char*)game->board;
		if(linear_board[input] != ' ') {
			continue;
		}

		linear_board[input] = game->turn;

		if(is_winner(game, game->turn)) {
			Game_print(format, game);
			printf("%c wins!\n", game->turn);
			running = false;
		} else if(strchr(linear_board, ' ') == NULL) {
			Game_print(format, game);
			puts("Cat's Game!");
			running = false;
		}

		game->turn = (game->turn == 'X') ? 'O' : 'X';

	} while(running);

	free(format);
};

static struct Game Game_new() {
	struct Game game;
	Game_set_board(&game, (char[3][3]){
		{' ', ' ', ' '},
		{' ', ' ', ' '},
		{' ', ' ', ' '}
	});
	game.turn = 'X';
	return game;
}

void TicTacToe_init() {
	system("clear");
	char *menu = read_file_data("./assets/menu.txt");
	puts(menu);

	char input;
	while(true) {
		input = getc(stdin);
		switch(input) {
			case '0':
				struct Game game = Game_new();
				Game_play(&game);
				free(menu);
				return;
			case '1':
				system("clear");
				free(menu);
				return;
			default:
				continue;
		}
	}
}