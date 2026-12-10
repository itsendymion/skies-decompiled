extern int game_rand(void);

/*
 * Ship-bonus condition 4 (ship_bonus_conditions): 50% chance, 1 when the
 * random number is even.
 */
int ship_bonus_condition_one_in_2(void) {
    return (game_rand() & 1) ^ 1;
}
