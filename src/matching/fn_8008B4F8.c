typedef signed char s8;
typedef unsigned int u32;

int battle_slot_is_able(s8 index);

/* AI condition (ai_tests[17]): no enemy slot (4-11) other than the
 * acting slot `skip` is present.
 */
u32 battle_ai_is_last_enemy(int skip) {
    int i;

    for (i = 4; i <= 0xB; i++) {
        if (i != skip && battle_slot_is_able((s8)i) != 0) {
            return 0;
        }
    }

    return 1;
}
