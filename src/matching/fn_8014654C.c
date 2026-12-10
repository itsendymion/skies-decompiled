typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8* ship_battle_table;

#define SCALE_FIELD(base, index)                   \
    do {                                           \
        s32 value = (base)[index];                 \
        s32 adjusted = (u32)value >> 31;           \
        adjusted += value;                         \
        (base)[index] = value + (adjusted >> 1);   \
    } while (0)

/*
 * Card effect handler 8 (card_effect_handlers): once per round (flag bit 0),
 * multiplies 13 gauge halfwords of the card's side by 1.5; ship_battle_end_round
 * divides them back at round end. Byte 7 reports whether it applied.
 */
void ship_card_effect_boost_gauge(s8* arg0) {
    s32 flag;
    u8* state;
    s16* values;

    arg0[7] = 0;

    if (arg0[1] == 0) {
        state = ship_battle_table;
        flag = state[0x29];
        if (flag & 1) {
            return;
        }

        /* player side: boost applied this round */
        state[0x29] = flag | 1;
        values = *(s16**)(ship_battle_table + 0x20);
        arg0[7] = 1;
        /* +0x1C, +0x20, +0x40, then value/extra of five 0x22-byte entries */
        SCALE_FIELD(values, 0x0E);
        SCALE_FIELD(values, 0x10);
        SCALE_FIELD(values, 0x20);
        SCALE_FIELD(values, 0x3B);
        SCALE_FIELD(values, 0x3D);
        SCALE_FIELD(values, 0x4C);
        SCALE_FIELD(values, 0x4E);
        SCALE_FIELD(values, 0x5D);
        SCALE_FIELD(values, 0x5F);
        SCALE_FIELD(values, 0x6E);
        SCALE_FIELD(values, 0x70);
        SCALE_FIELD(values, 0x7F);
        SCALE_FIELD(values, 0x81);
        return;
    }

    state = ship_battle_table;
    flag = state[0x2A];
    if (flag & 1) {
        return;
    }

    /* enemy side */
    state[0x2A] = flag | 1;
    values = *(s16**)(ship_battle_table + 0x24);
    arg0[7] = 1;
    SCALE_FIELD(values, 0x0E);
    SCALE_FIELD(values, 0x10);
    SCALE_FIELD(values, 0x20);
    SCALE_FIELD(values, 0x3B);
    SCALE_FIELD(values, 0x3D);
    SCALE_FIELD(values, 0x4C);
    SCALE_FIELD(values, 0x4E);
    SCALE_FIELD(values, 0x5D);
    SCALE_FIELD(values, 0x5F);
    SCALE_FIELD(values, 0x6E);
    SCALE_FIELD(values, 0x70);
    SCALE_FIELD(values, 0x7F);
    SCALE_FIELD(values, 0x81);
}
