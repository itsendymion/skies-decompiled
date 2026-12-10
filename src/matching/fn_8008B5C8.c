typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 battle_round_counter;

/* Predicate-table entry (ai_tests[11]): tests the cycle counter
   battle_round_counter (set to 1 at init, incremented by battle_phase_upkeep per new
   round while both slot groups are active) against 1. */
u32 battle_ai_round_is_1(void) {
    return (s8)battle_round_counter == 1;
}
