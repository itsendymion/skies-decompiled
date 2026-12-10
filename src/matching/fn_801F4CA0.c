typedef signed char s8;
typedef signed short s16;
typedef int s32;

extern s8 inventory_count_in_list(s16 identifier, s32 query);

s8 moon_stones_owned_mask(void)
{
    s32 i;
    s8 mask;

    mask = 0;
    for (i = 0; i < 6; i++) {
        if (inventory_count_in_list((s16)(0x146 + i), 4) != 0) {
            mask |= 1 << i;
        }
    }

    return mask;
}
