typedef signed short s16;
typedef signed int s32;

/* Maps an animation/action id in 0x9E..0xFE to the first id of its range
   group. Other values are returned unchanged. */
s16 battle_action_id_range_group(s16 value) {
    s16 ranges[23][2] = {
        {0x009e, 0x00a2},
        {0x00a3, 0x00a7},
        {0x00a8, 0x00ac},
        {0x00ad, 0x00b1},
        {0x00b2, 0x00b6},
        {0x00b7, 0x00bb},
        {0x00bc, 0x00c0},
        {0x00c1, 0x00c5},
        {0x00c6, 0x00ca},
        {0x00cb, 0x00cf},
        {0x00d0, 0x00d4},
        {0x00d5, 0x00d9},
        {0x00da, 0x00de},
        {0x00df, 0x00e3},
        {0x00e4, 0x00e8},
        {0x00e9, 0x00ed},
        {0x00ee, 0x00f2},
        {0x00f3, 0x00f6},
        {0x00f7, 0x00f8},
        {0x00f9, 0x00fa},
        {0x00fb, 0x00fc},
        {0x00fd, 0x00fe},
        {-1, -1},
    };
    s32 current = value;

    if (current >= 0x9e) {
        goto scan;
    }
    goto done;

done:
    return value;

scan:
    {
        s16 (*range)[2] = ranges;
        s32 index = 0;

        while ((*range)[0] != -1) {
            if (current >= (*range)[0] && current <= (*range)[1]) {
                return ranges[index][0];
            }
            range++;
            index++;
        }
    }

    return value;
}

/* Matching-only storage: pads the unit's .rodata to the retail 0x60 bytes. */
const s32 fn_80008274_rodata_padding = 0;
