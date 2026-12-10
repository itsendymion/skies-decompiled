typedef signed int s32;

extern s32 battle_match_dispatch_entries(void* arg0, void* arg1, void* arg2);

/* Runs the battle match dispatch over a whole entry table (no node). */
s32 battle_match_dispatch_entry_table(void* arg0, void* arg1) {
    return battle_match_dispatch_entries(arg0, arg1, 0);
}
