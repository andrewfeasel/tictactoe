#include "tictactoe.h"

static void Game_print(struct Game *game) {
    printf("Turn: %c\n", game->turn);
    puts("------------");
    for(int i = 0; i < 3; i++) {
        printf("[%c] [%c] [%c]\n", game->board[i][0], game->board[i][1], game->board[i][2]);
    }
    puts("------------");
}

static void Game_set_board(struct Game *game, char board[3][3]) {
    memcpy(game->board, board, sizeof(char[3][3]));
}

static bool is_winner(struct Game *game, char player) {
    bool result = false;
    for(int i = 0; i < 3; i++) {
        if((
            game->board[i][0] == player &&
            game->board[i][1] == player && 
            game->board[i][2] == player
        ) || (
            game->board[0][i] == player &&
            game->board[1][i] == player &&
            game->board[2][i] == player
        )) {
            result = true;
            break;
        }
    }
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
static void Game_free(struct Game *game) {
    free(game); 
}
static bool catsgame(struct Game *game) {
    return strchr((char*)game->board, ' ') == NULL;
}

void Game_play(struct Game *game) {
    bool running = true;
    do {
        system("clear");
        Game_print(game);
        
        puts("Insert next move: ");
        char input = fgetc(stdin) - '0';
        char *linear_board = (char*)game->board;
        
        if(linear_board[input] == ' ') {
            linear_board[input] = game->turn;
            if(catsgame(game)){
                puts("Cat's Game!");
                running = false;
            } else if(is_winner(game, game->turn)) {
                running = false;
                printf("%c wins!");
            }

            game->turn = game->turn == 'X' ? 'O' : 'X';
        } else {
            continue;
        }
    } while(running);
    
    Game_free(game);
};

struct Game *Game_new() {
    struct Game *game = malloc(sizeof(struct Game));
    Game_set_board(game, (char[3][3]){
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    });
    game->turn = 'X';
    return game;
}