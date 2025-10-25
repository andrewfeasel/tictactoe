#include "tictactoe.h"

int main(int argc, char **argv) {
    struct Game *game = Game_new();
    Game_play(game);
    return 0;
}