#include "battle/boot/entry_init.h"

/*
 * Returns 1 when bit `index` of the learned-skill bitset at member record
 * +0x2C is set (member = 0x5C-byte record of game_progress).
 */
s32 party_member_has_learned(u8* base, s8 index) {
    s32 mask = 1;

    if (((s8)base[(index / 8) + 0x2C] & (mask << (index % 8))) != 0) {
        return 1;
    }
    return 0;
}
