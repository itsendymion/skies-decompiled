typedef unsigned char u8;
typedef unsigned int u32;

#define SRC_BYTES ((u8 *)src)
#define DST_BYTES ((u8 *)dst)
#define SRC_WORDS ((u32 *)src)
#define DST_WORDS ((u32 *)dst)

void fn_8025CA54(void *dst, const void *src, u32 count) {
    u32 loops = (-(u32)dst) & 3;

    SRC_BYTES = (u8 *)src - 1;
    DST_BYTES = (u8 *)dst - 1;

    if (loops != 0) {
        count -= loops;
        do {
            *++DST_BYTES = *++SRC_BYTES;
        } while (--loops != 0);
    }

    SRC_WORDS = (u32 *)(SRC_BYTES + 1) - 1;
    DST_WORDS = (u32 *)(DST_BYTES + 1) - 1;
    loops = count >> 5;

    if (loops != 0) {
        do {
            *++DST_WORDS = *++SRC_WORDS;
            *++DST_WORDS = *++SRC_WORDS;
            *++DST_WORDS = *++SRC_WORDS;
            *++DST_WORDS = *++SRC_WORDS;
            *++DST_WORDS = *++SRC_WORDS;
            *++DST_WORDS = *++SRC_WORDS;
            *++DST_WORDS = *++SRC_WORDS;
            *++DST_WORDS = *++SRC_WORDS;
        } while (--loops != 0);
    }

    loops = (count & 31) >> 2;
    if (loops != 0) {
        do {
            *++DST_WORDS = *++SRC_WORDS;
        } while (--loops != 0);
    }

    SRC_BYTES = (u8 *)(SRC_WORDS + 1) - 1;
    DST_BYTES = (u8 *)(DST_WORDS + 1) - 1;
    count &= 3;

    if (count != 0) {
        do {
            *++DST_BYTES = *++SRC_BYTES;
        } while (--count != 0);
    }
}
