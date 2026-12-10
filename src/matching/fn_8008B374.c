extern int game_rand(void);

/* AI condition (ai_tests[23]): 31% random chance
 * (rand() % 100 <= 30).
 */
int battle_ai_chance_31(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x1E) {
        return 1;
    }

    return 0;
}
