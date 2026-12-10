typedef struct Fn8008B9C8State {
    unsigned char pad[0x14];
    int value0;
    int value1;
} Fn8008B9C8State;

/* Predicate-table entry (ai_tests[0]) called with the slot's
   battle_members record: true when +0x18 equals +0x14 (siblings compare +0x14
   with +0x18 / 2, / 4, / 10; a current/maximum pair). */
int battle_ai_hp_is_full(int unused, Fn8008B9C8State *state) {
    int value1 = state->value1;
    int value0 = state->value0;

    return value1 == value0;
}
