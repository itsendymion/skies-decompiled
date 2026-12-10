extern int game_rand(void);

/* AI condition (ai_tests[29]): 91% random chance
 * (rand() % 100 <= 90).
 */
int battle_ai_chance_91(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x5A) {
        return 1;
    }

    return 0;
}
