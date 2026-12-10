typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 battle_round_counter;

/* AI condition (ai_tests[15]): the round counter battle_round_counter is 8. */
u32 battle_ai_round_is_8(void) {
    return (s8)battle_round_counter == 8;
}
