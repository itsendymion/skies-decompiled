typedef unsigned int u32;

extern u32 battle_next_id;

/* Issues the next id: increments battle_next_id and wraps to 65000 once the
   old value exceeds 65500. */
u32 battle_issue_next_id(void) {
    u32 value = battle_next_id;

    battle_next_id = value + 1;
    if (value > 0xFFDC) {
        battle_next_id = 0xFDE8;
    }
    return battle_next_id;
}
