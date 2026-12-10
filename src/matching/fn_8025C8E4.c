typedef unsigned char u8;
typedef unsigned int u32;

#define SRC_BYTES ((u8 *)src)
#define DST_BYTES ((u8 *)dst)
#define SRC_WORDS ((u32 *)src)
#define DST_WORDS ((u32 *)dst)

void fn_8025C8E4(void *dst, const void *src, u32 count) {
    u32 loops;
    u32 first_word;
    u32 second_word;
    u32 source_align;
    u32 left_shift;
    u32 right_shift;

    loops = (-(u32)dst) & 3;
    SRC_BYTES = (u8 *)src - 1;
    DST_BYTES = (u8 *)dst - 1;

    if (loops != 0) {
        count -= loops;
        do {
            *++DST_BYTES = *++SRC_BYTES;
        } while (--loops != 0);
    }

    source_align = (u32)(SRC_BYTES + 1) & 3;
    left_shift = source_align << 3;
    right_shift = 32 - left_shift;
    SRC_BYTES -= source_align;
    SRC_WORDS = (u32 *)(SRC_BYTES + 1) - 1;
    DST_WORDS = (u32 *)(DST_BYTES + 1) - 1;

    loops = count >> 3;
    first_word = *++SRC_WORDS;
    do {
        second_word = *++SRC_WORDS;
        *++DST_WORDS = (first_word << left_shift) | (second_word >> right_shift);
        first_word = *++SRC_WORDS;
        *++DST_WORDS = (second_word << left_shift) | (first_word >> right_shift);
    } while (--loops != 0);

    if (count & 4) {
        second_word = *++SRC_WORDS;
        *++DST_WORDS = (first_word << left_shift) | (second_word >> right_shift);
    }

    SRC_BYTES = (u8 *)(SRC_WORDS + 1) - 1;
    DST_BYTES = (u8 *)(DST_WORDS + 1) - 1;
    count &= 3;

    if (count != 0) {
        SRC_BYTES -= 4 - source_align;
        do {
            *++DST_BYTES = *++SRC_BYTES;
        } while (--count != 0);
    }
}
