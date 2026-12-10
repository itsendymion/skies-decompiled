/* AI condition (ai_tests[61]): the acting record's s16 at +0x00 is zero. */
int battle_ai_actor_word0_is_zero(void *arg0, short *arg1) {
    return !(int)arg1[0];
}
