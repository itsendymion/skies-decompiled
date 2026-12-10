extern int game_rand(void);

/*
 * Special drop-chance predicate for chance 102 (battle_drop_chance_predicates[1]):
 * true one time in ten.
 */
int battle_drop_chance_102(void) {
    return game_rand() % 10 == 0;
}
