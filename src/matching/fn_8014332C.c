extern int game_rand(void);

int ship_bonus_condition_one_in_100(void) {
    return game_rand() % 100 == 0;
}
