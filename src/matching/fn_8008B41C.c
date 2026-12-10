extern int game_rand(void);

/* AI condition (ai_tests[21]): 11% random chance
 * (rand() % 100 <= 10).
 */
int battle_ai_chance_11(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x0A) {
        return 1;
    }

    return 0;
}
