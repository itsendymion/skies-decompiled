extern int battle_slots[];
extern unsigned short battle_slot_wait_counters[];

/* Sets slot record battle_slots[index] (16 bytes) state word to `value`,
   clears its byte +9 and the slot counter battle_slot_wait_counters[index]. */
void battle_slot_state_set_and_restart(short index, int value) {
    battle_slots[index * 4] = value;
    ((unsigned char*)battle_slots)[index * 16 + 9] = 0;
    battle_slot_wait_counters[index] = 0;
}
