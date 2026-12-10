#include "battle/boot/entry_init.h"

/*
 * Returns word `index` of the six-word array at +0x60 of 0x78-byte
 * character record `slot` in party_derived_stats (no bounds check).
 */
void* party_member_magic_exp_to_next(s32 slot, s32 index) {
    s32 slot_offset;
    void** row;

    slot_offset = slot * 0x78;
    row = (void**)(party_derived_stats + slot_offset + 0x60);
    return row[index];
}
