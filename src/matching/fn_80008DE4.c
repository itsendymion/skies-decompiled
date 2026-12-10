extern unsigned short battle_state[];

/* Sets the global match group filter (battle_state + 0xF0) read by
   battle_match_dispatch_entries. */
void battle_match_set_group_filter(unsigned short arg0) {
    /* Halfword index 0x78 is byte offset 0xF0. */
    battle_state[0x78] = arg0;
}
