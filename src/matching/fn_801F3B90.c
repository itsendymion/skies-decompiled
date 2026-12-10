#include "battle/boot/entry_init.h"

s32 party_insert_member(s32 member)
{
    s8 *party = (s8 *)(game_progress + 0x328);
    s32 i;
    s32 pass;
    s32 k;
    s8 *slot;
    s8 second;
    s8 *next;
    s8 first;

    for (i = 0; i < 4; i++) {
        if ((s8)game_progress[0x328 + i] == member) {
            return 0;
        }
        if ((s8)game_progress[0x328 + i] == -1) {
            party[i] = member;
            party_derived_stats[0x2D4]++;
            for (pass = 0; pass < 4; pass++) {
                for (k = 0; k < 3; k++) {
                    slot = party + k;
                    next = slot + 1;
                    first = *slot;
                    second = *next;
                    if (second != -1 && first > second) {
                        *slot = second;
                        *next = first;
                    }
                }
            }
            party_refresh_summary();
            return 1;
        }
    }
    return 0;
}
