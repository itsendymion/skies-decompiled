extern int game_rand_state;

void game_srand(int value) {
    game_rand_state = value;
}
