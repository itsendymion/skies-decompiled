extern int game_rand(void);

/* AI condition (ai_tests[26]): 61% random chance
 * (rand() % 100 <= 60).
 */
int battle_ai_chance_61(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x3C) {
        return 1;
    }

    return 0;
}
