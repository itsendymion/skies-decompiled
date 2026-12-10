extern int game_rand(void);

/* AI condition (ai_tests[28]): 81% random chance
 * (rand() % 100 <= 80).
 */
int battle_ai_chance_81(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x50) {
        return 1;
    }

    return 0;
}
