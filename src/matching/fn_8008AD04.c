int battle_slot_is_able(signed char index);

/* AI condition (ai_tests[54]): at most three enemy slots (4-11)
 * are present.
 */
int battle_ai_at_most_three_enemies(void) {
    int index;
    int count = 0;

    for (index = 4; index <= 0xB; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            count++;
        }
    }

    if (count > 3) {
        return 0;
    }

    return 1;
}
