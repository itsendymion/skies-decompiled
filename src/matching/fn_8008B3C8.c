extern int game_rand(void);

/* AI condition (ai_tests[22]): 21% random chance
 * (rand() % 100 <= 20).
 */
int battle_ai_chance_21(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x14) {
        return 1;
    }

    return 0;
}
