extern int game_rand(void);

int ship_bonus_condition_one_in_5(void) {
    return game_rand() % 5 == 0;
}
