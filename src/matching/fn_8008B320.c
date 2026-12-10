extern int game_rand(void);

/* AI condition (ai_tests[24]): 41% random chance
 * (rand() % 100 <= 40).
 */
int battle_ai_chance_41(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x28) {
        return 1;
    }

    return 0;
}
