#include "battle/boot/entry_init.h"

extern u32 event_flag_bits[];
extern u8 party_route[];
typedef struct PartyAddMemberEntry {
    u32 first_00;
    u32 values_04[6];
} PartyAddMemberEntry;

extern PartyAddMemberEntry party_catch_up_table[];

extern void inventory_add_category1(s16 value);
extern void inventory_add_category2(s16 value);
extern s32 party_insert_member(s32 member);
extern void party_member_set_experience(s32 member, u32 value);
extern void party_member_set_magic_experience(s32 member, s32 index, u32 value);

static inline void fn_801F3CB0_set(u32 bit)
{
    event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
}

static inline void fn_801F3CB0_apply(void)
{
    s32 k;
    s32 j;
    u8 *record;

    for (k = 3; k <= 5; k++) {
        record = game_progress + k * 0x5C;
        party_member_set_experience(k, *(u32 *)(record + 0x24) + party_catch_up_table[k - 3].first_00);
        for (j = 0; j < 6; j++) {
            party_member_set_magic_experience(k, j, *(u32 *)(record + 0x44 + j * 4) + party_catch_up_table[k - 3].values_04[j]);
        }
    }
    for (k = 3; k <= 5; k++) {
        record = game_progress + k * 0x5C;
        *(s16 *)(record + 0x18) = *(s16 *)(record + 0x1A);
        record[0x0D] = record[0x0E];
    }
}

s32 party_add_member(s32 member)
{
    u8 *stats;

    fn_801F3CB0_set(member + 0x408);
    fn_801F3CB0_set(member + 0x402);
    stats = game_progress + member * 0x5C;
    inventory_add_category0(*(s16 *)(stats + 0x10));
    if (*(s16 *)(stats + 0x12) != -1) {
        inventory_add_category1(*(s16 *)(stats + 0x12));
    }
    if (*(s16 *)(stats + 0x14) != -1) {
        inventory_add_category2(*(s16 *)(stats + 0x14));
    }
    if (party_insert_member(member) != 0) {
        if (member == 2) {
            game_progress[0xB50] |= 4;
        }
        if (member == 5 && *(s32 *)(party_route + 4) == 0x11) {
            fn_801F3CB0_apply();
        }
        party_refresh_summary();
        return 1;
    }
    inventory_take_category0(*(s16 *)(stats + 0x10));
    return 0;
}
