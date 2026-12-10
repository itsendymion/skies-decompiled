typedef signed short s16;

extern void battle_match_dispatch_pair(void* arg0, int arg1, int arg2, int arg3);

/* Runs battle_match_dispatch_pair over `arg5` while the actor's selector pair
   (state +0x6/+0x8) is temporarily set to (arg1, arg2). */
void battle_match_dispatch_entries_temporary(void* arg0, s16 arg1, s16 arg2, int arg3, int arg4, int arg5) {
    void* inner = *(void**)((char*)arg0 + 0x24);
    s16* values = *(s16**)((char*)inner + 0x4C);
    s16 old6 = values[3];
    s16 old8 = values[4];

    values[3] = arg1;
    values[4] = arg2;
    battle_match_dispatch_pair(arg0, arg5, arg3, arg4);
    values[3] = old6;
    values[4] = old8;
}
