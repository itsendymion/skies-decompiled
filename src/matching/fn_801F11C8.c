typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern s8 magic_records[];
extern u8 game_progress[];
extern u8 party_derived_stats[];

/*
 * Applies item arg2's restore effect to member arg1: code 0x1F adds the
 * item amount up to the maximum, anything else restores to the maximum.
 * Member 6 uses a separate s32 value capped by party_derived_stats + 0x2DC.
 */
void party_member_apply_item_restore(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s8 *entry;
    u8 *base;
    u8 *limit_base;
    u8 *slot;
    s32 value;
    s32 limit;

    entry = magic_records + (arg2 * 0x30);

    if (arg1 == 6) {
        base = game_progress;
        limit_base = party_derived_stats;
        if (entry[0x15] == 0x1F) {
            /* Amount x10 for member 6. */
            value = *(s32 *)(base + 0x157C) + (*(s16 *)(entry + 0x2A) * 10);
            limit = *(s32 *)(limit_base + 0x2DC);
            *(s32 *)(base + 0x157C) = value;
            if (value > limit) {
                *(s32 *)(base + 0x157C) = limit;
            }
            return;
        }

        *(s32 *)(base + 0x157C) = *(s32 *)(limit_base + 0x2DC);
        return;
    }

    base = game_progress;
    slot = base + (arg1 * 0x5C);
    if (entry[0x15] == 0x1F) {
        value = *(s16 *)(slot + 0x18) + *(s16 *)(entry + 0x1C);
        *(s16 *)(slot + 0x18) = value;
        if (*(s16 *)(slot + 0x18) > *(s16 *)(slot + 0x1A)) {
            *(s16 *)(slot + 0x18) = *(s16 *)(slot + 0x1A);
        }
        return;
    }

    *(s16 *)(slot + 0x18) = *(s16 *)(slot + 0x1A);
}
