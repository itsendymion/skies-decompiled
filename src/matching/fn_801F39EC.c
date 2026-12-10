#include "battle/boot/entry_init.h"

extern u32 event_flag_bits[];

static inline void fn_801F39EC_set(u32 bit)
{
    event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
}

static inline void fn_801F39EC_clear(u32 bit)
{
    event_flag_bits[bit >> 5] &= ~(1 << (bit & 0x1F));
}

s32 party_remove_member(s32 member)
{
    u8 *stats;
    s32 i;

    fn_801F39EC_clear(member + 0x408);
    fn_801F39EC_set(member + 0x402);
    stats = game_progress + member * 0x5C;
    for (i = 0; i < 4; i++) {
        if ((s8)game_progress[0x328 + i] == member) {
            for (; i < 3; i++) {
                game_progress[0x328 + i] = game_progress[0x329 + i];
            }
            ((s8 *)game_progress)[0x328 + i] = -1;
            party_derived_stats[0x2D4]--;
            inventory_take_category0(*(s16 *)(stats + 0x10));
            *(s16 *)(stats + 0x12) = -1;
            *(s16 *)(stats + 0x14) = -1;
            party_refresh_summary();
            if (member == 2) {
                game_progress[0xB50] &= ~4;
            }
            return 1;
        }
    }
    return 0;
}
