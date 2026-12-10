extern int game_rand(void);

/* AI condition (ai_tests[27]): 71% random chance
 * (rand() % 100 <= 70).
 */
int battle_ai_chance_71(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x46) {
        return 1;
    }

    return 0;
}
