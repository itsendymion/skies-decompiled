extern int game_rand(void);

/*
 * Special drop-chance predicate for chance 103 (battle_drop_chance_predicates[2]):
 * true one time in five.
 */
int battle_drop_chance_103(void) {
    return game_rand() % 5 == 0;
}
