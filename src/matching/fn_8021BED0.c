typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern s8 game_progress[];

void ship_stats_entry_state_reset(void)
{
    s32 i;

    game_progress[0x1568] = -1;
    game_progress[0x1569] = 0;
    *(s32 *)&game_progress[0x157c] = 0;

    for (i = 0; i < 17; i++) {
        game_progress[0x156a + i] = 0;
    }

    for (i = 0; i < 8; i++) {
        ((s16 *)&game_progress[0x1580])[i] = -1;
    }
}
