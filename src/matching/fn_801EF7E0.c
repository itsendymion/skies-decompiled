typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern s8 game_progress[];
extern u8 party_derived_stats[];

extern void party_member_derive_numbers(s32 index);
extern void party_work_out_vyse_title(void);

void party_refresh_summary(void)
{
    u8 *state = party_derived_stats;
    s32 i;
    s32 member;
    s32 flag;
    s16 first = 0;
    s16 second = 0;

    ((s8 *)state)[0x2D5] = -1;
    ((s8 *)state)[0x2D6] = -1;
    ((s8 *)state)[0x2D7] = -1;
    ((s8 *)state)[0x2D8] = -1;
    ((s8 *)state)[0x2D9] = -1;
    state[0x2D4] = 0;
    for (i = 0; i < 4; i++) {
        if (game_progress[0x328 + i] != -1) {
            state[0x2D4]++;
        }
    }
    for (i = 0; i < 6; i++) {
        party_member_derive_numbers(i);
    }
    flag = 0;
    for (i = 0; i < 4; i++) {
        member = game_progress[0x328 + i];
        if (member == -1) {
            break;
        }
        if ((*(u32 *)(party_derived_stats + member * 0x78 + 0x14) >> 16) & 1) {
            flag = 1;
        }
        first += *(s16 *)(state + member * 0x78 + 0x8);
        second += *(s16 *)(state + member * 0x78 + 0x6);
    }
    if (first >= 100) {
        first = 99;
    }
    if (second >= 100) {
        second = 99;
    }
    *(s16 *)(state + 0x2D0) = first;
    *(s16 *)(state + 0x2D2) = second;
    if (flag == 1) {
        *(s16 *)(state + 0x2D2) = 0;
    }
    party_work_out_vyse_title();
}
