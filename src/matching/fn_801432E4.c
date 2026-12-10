extern int game_rand(void);

int ship_bonus_condition_one_in_10(void) {
    return game_rand() % 10 == 0;
}
