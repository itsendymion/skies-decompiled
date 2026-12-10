/* AI condition (ai_tests[60]): the acting record's s16 at +0x24 or
 * +0x26 equals 1.
 */
int battle_ai_actor_word24_or_26_is_one(void *arg0, short *arg1) {
    if (arg1[0x12] == 1) {
        return 1;
    }

    return arg1[0x13] == 1;
}
