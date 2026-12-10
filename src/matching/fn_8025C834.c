typedef unsigned char u8;
typedef unsigned int u32;

void fn_8025C834(u8 *dst, const u8 *src, u32 count) {
    u32 loops;
    u32 source_align;
    u32 left_shift;
    u32 right_shift;
    const u8 *src_cursor;
    u8 *dst_cursor;
    u32 align;
    u32 word;
    u32 prev;

    dst_cursor = dst + count;
    src_cursor = src + count;
    align = (u32)dst_cursor & 3;

    if (align != 0) {
        count -= align;
        do {
            *--dst_cursor = *--src_cursor;
        } while (--align != 0);
    }

    source_align = (u32)src_cursor & 3;
    left_shift = source_align << 3;
    right_shift = 32 - left_shift;
    loops = count >> 3;
    src_cursor += 4 - source_align;
    prev = *(const u32 *)(src_cursor -= 4);

    do {
        word = *(const u32 *)(src_cursor - 4);
        *(u32 *)(dst_cursor - 4) = (word << left_shift) | (prev >> right_shift);
        src_cursor -= 8;
        prev = *(const u32 *)src_cursor;
        *(u32 *)(dst_cursor - 8) = (prev << left_shift) | (word >> right_shift);
        dst_cursor -= 8;
    } while (--loops != 0);

    if ((count & 4) != 0) {
        word = *(const u32 *)(src_cursor - 4);
        src_cursor -= 4;
        *(u32 *)(dst_cursor - 4) = (word << left_shift) | (prev >> right_shift);
        dst_cursor -= 4;
    }

    count &= 3;
    if (count == 0) {
        return;
    }

    src_cursor += source_align;
    do {
        *--dst_cursor = *--src_cursor;
    } while (--count != 0);
}
