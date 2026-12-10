#include "battle/boot/entry_init.h"

void* party_member_exp_to_next_level(s32 slot) {
    s32 slot_offset;

    slot_offset = slot * 0x78;
    return *(void**)(party_derived_stats + slot_offset + 0x18);
}
