typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

extern void ninja_records_copy_first_word(void* arg0, void* arg1, s16 arg2, int arg3);

/* Applies (arg1 >= 0) or clears (arg1 == -1) an actor's record-word
   selection through ninja_records_copy_first_word and mirrors it in state flag 0x02000000. */
void battle_actor_apply_record_selection(void* arg0, int arg1) {
    u8* inner;
    u8* object;

    inner = *(u8**)((u8*)arg0 + 0x24);
    object = *(u8**)(inner + 0x4C);
    ninja_records_copy_first_word(
        *(void**)(*(u8**)(inner + 0x10) + 0x2C),
        *(void**)(object + 0x154),
        *(s16*)(inner + 0x14),
        arg1);

    if ((s16)arg1 == -1) {
        *(u32*)(object + 0xEC) &= ~0x02000000U;
    } else {
        *(u32*)(object + 0xEC) |= 0x02000000U;
    }
}
