typedef unsigned int u32;
typedef unsigned char u8;

/* Counts consecutive (value, nonzero) word pairs of the effect input's list,
 * starting at `index`; stops at the first pair whose second word is 0. */
u32 effect_param_pairs_count(u8 *owner, u32 index) {
    u32 result = 0;
    int stop = 0;
    u32 *cursor = *(u32 **)(*(u8 **)(owner + 0x1C8) + 0x10);
    u32 count = *cursor;

    cursor++;
    if (index >= count) {
        return 0;
    }

    cursor += index;
    while (index < count && stop == 0) {
        /* Reads one word past the list when index == count - 1. */
        if (cursor[1] == 0) {
            stop = 1;
        } else {
            result++;
            cursor += 2;
            index += 2;
        }
    }

    return result;
}
