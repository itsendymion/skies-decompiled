typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern s16 bit_array_set_clear_test(s16 index, u32 *selection, s16 mode);

void ninja_records_apply_selection_bitset(u8 *src, u8 *dst, s16 count, u32 *selection, s16 requested_count) {
    u32 *saved_selection;
    u8 *src_iter;
    u8 *dst_iter;
    s16 limit;
    s16 i;

    saved_selection = selection;

    if (requested_count > 0 && requested_count < count) {
        limit = requested_count;
    } else {
        limit = count;
    }

    src_iter = src;
    dst_iter = dst;

    for (i = 0; i < limit; i++) {
        if (bit_array_set_clear_test(i, saved_selection, 2) != 0) {
            *(u32 *)dst_iter = *(u32 *)src_iter;
        } else {
            *(u32 *)dst_iter |= 8;
        }

        src_iter += 0x34;
        dst_iter += 0x34;
    }
}
