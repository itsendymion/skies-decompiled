typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern u8 game_progress[];
extern u8 *growth_tables;

void party_member_learn_super_moves(s32 selector)
{
    s8 index;
    u8 *record;
    s8 *state;

    state = (s8 *)(growth_tables + 0xB40);
    record = game_progress + (selector * 0x5C);
    index = 0x24;
    do {
        s8 state_selector = state[0];
        s8 threshold = state[1];
        state += 2;

        if (state_selector == selector && threshold <= *(s16 *)(record + 0x16)) {
            record[(index / 8) + 0x2C] |= 1 << (index % 8);
        }
        index++;
    } while (index < 0x3C);
}
