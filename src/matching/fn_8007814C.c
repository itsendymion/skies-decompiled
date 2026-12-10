typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern u8 game_progress[];
extern u8 party_derived_stats[];
extern u8 *battle_members[];

void battle_party_slot_load_record(s32 index)
{
    s32 active;
    u8 *source;
    u8 *state;
    u8 *output;
    s16 value;

    active = *(s8 *)(game_progress + 0x328 + index);
    if (active < 0) {
        return;
    }

    source = battle_members[index];
    state = game_progress + active * 0x5C;
    output = party_derived_stats + active * 0x78;

    *(s16 *)(state + 0x10) = *(s16 *)(source + 0xB6);
    *(s16 *)(state + 0x12) = *(s16 *)(source + 0x102);
    *(s16 *)(state + 0x14) = *(s16 *)(source + 0x104);
    *(u8 *)(state + 0x0D) = *(u8 *)(source + 0xFE);

    if (*(s32 *)(source + 0x14) == 0) {
        *(s32 *)(source + 0x14) = 1;
    }

    *(s16 *)(state + 0x18) = *(s32 *)(source + 0x14);
    *(s16 *)(state + 0x20) = *(s16 *)(source + 0xB4);
    *(u8 *)(state + 0x0C) = *(u8 *)(source + 0x106);
    *(s16 *)(state + 0x22) = *(s16 *)(source + 0x108);
    *(u8 *)(state + 0x0F) = *(u8 *)(source + 0x100);
    *(u8 *)(state + 0x0D) = *(u8 *)(source + 0xFE);
    *(u8 *)(state + 0x0E) = *(u8 *)(source + 0xFF);

    if ((s8)state[0x0D] > (s8)state[0x0E]) {
        state[0x0D] = state[0x0E];
    }

    value = (s8)source[0xB8];
    *(s16 *)(output + 0x00) = value;
    output[0x02] = source[0xB9];
    *(s16 *)(output + 0x0E) = *(s16 *)(source + 0xBA);
    *(s16 *)(output + 0x1C) = *(s16 *)(source + 0xBC);
    *(s16 *)(output + 0x1E) = *(s16 *)(source + 0xBE);
    *(s16 *)(output + 0x20) = *(s16 *)(source + 0xC0);
    *(s16 *)(output + 0x22) = *(s16 *)(source + 0xC2);
    *(s16 *)(output + 0x24) = *(s16 *)(source + 0xC4);
    *(s16 *)(output + 0x26) = *(s16 *)(source + 0xC6);
    *(s16 *)(output + 0x28) = *(s16 *)(source + 0xC8);
    *(s16 *)(output + 0x2A) = *(s16 *)(source + 0xCA);
    *(s16 *)(output + 0x2C) = *(s16 *)(source + 0xCC);
    *(s16 *)(output + 0x2E) = *(s16 *)(source + 0xCE);
    *(s16 *)(output + 0x30) = *(s16 *)(source + 0xD0);
    *(s16 *)(output + 0x32) = *(s16 *)(source + 0xD2);
    *(s16 *)(output + 0x34) = *(s16 *)(source + 0xD4);
    *(s16 *)(output + 0x36) = *(s16 *)(source + 0xD6);
    *(s16 *)(output + 0x38) = *(s16 *)(source + 0xD8);
    *(s16 *)(output + 0x3A) = *(s16 *)(source + 0xDA);
    *(s16 *)(output + 0x3C) = *(s16 *)(source + 0xDC);
    *(s16 *)(output + 0x3E) = *(s16 *)(source + 0xDE);
    *(s16 *)(output + 0x40) = *(s16 *)(source + 0xE0);
    *(s16 *)(output + 0x42) = *(s16 *)(source + 0xE2);
    *(s16 *)(output + 0x44) = *(s16 *)(source + 0xE4);
    *(s16 *)(output + 0x46) = *(s16 *)(source + 0xE6);
    *(s16 *)(output + 0x48) = *(s16 *)(source + 0xE8);
    *(s16 *)(output + 0x4A) = *(s16 *)(source + 0xEA);
    *(s16 *)(output + 0x4C) = *(s16 *)(source + 0xEC);
    *(s16 *)(output + 0x4E) = *(s16 *)(source + 0xEE);
    *(s16 *)(output + 0x50) = *(s16 *)(source + 0xF0);
    *(s16 *)(output + 0x52) = *(s16 *)(source + 0xF2);
    *(s16 *)(output + 0x54) = *(s16 *)(source + 0xF4);
    *(s16 *)(output + 0x56) = *(s16 *)(source + 0xF6);
    *(s16 *)(output + 0x58) = *(s16 *)(source + 0xF8);
    *(s16 *)(output + 0x5A) = *(s16 *)(source + 0xFA);
    *(s16 *)(output + 0x5C) = *(s16 *)(source + 0xFC);
}
