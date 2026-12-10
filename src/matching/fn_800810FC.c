extern int battle_slots[];
extern unsigned short battle_slot_wait_counters[];

void battle_slot_state_reset_to_4(int index) {
    short slot = (short)index;

    battle_slots[slot * 4] = 4;
    ((unsigned char *)battle_slots)[slot * 16 + 9] = 0;
    battle_slot_wait_counters[slot] = 0;
}
