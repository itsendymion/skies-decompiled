typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

extern u8 game_progress[];

/* Returns the s16 at +0x1C of the 0x5C-byte record selected by slot map
   byte game_progress[0x328 + arg0]. */
int battle_party_slot_record_value_1c(s16 arg0) {
    u8 *base = game_progress;
    s8 slot = *(s8 *)(base + 0x328 + arg0);

    return *(s16 *)(base + (slot * 0x5C) + 0x1C);
}
