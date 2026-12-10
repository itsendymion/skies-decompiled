extern int game_rand(void);

/* AI condition (ai_tests[25]): 51% random chance
 * (rand() % 100 <= 50).
 */
int battle_ai_chance_51(void) {
    int roll = game_rand() % 100;

    if (roll <= 0x32) {
        return 1;
    }

    return 0;
}
