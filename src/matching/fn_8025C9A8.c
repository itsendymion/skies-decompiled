typedef unsigned char u8;
typedef unsigned int u32;

#define SRC_BYTES ((u8 *)src)
#define DST_BYTES ((u8 *)dst)
#define SRC_WORDS ((u32 *)src)
#define DST_WORDS ((u32 *)dst)

void fn_8025C9A8(void *dst, const void *src, u32 count) {
    u32 loops;

    SRC_BYTES = (u8 *)src + count;
    DST_BYTES = (u8 *)dst + count;
    loops = (u32)DST_BYTES & 3;

    if (loops != 0) {
        count -= loops;
        do {
            *--DST_BYTES = *--SRC_BYTES;
        } while (--loops != 0);
    }

    loops = count >> 5;
    if (loops != 0) {
        do {
            *--DST_WORDS = *--SRC_WORDS;
            *--DST_WORDS = *--SRC_WORDS;
            *--DST_WORDS = *--SRC_WORDS;
            *--DST_WORDS = *--SRC_WORDS;
            *--DST_WORDS = *--SRC_WORDS;
            *--DST_WORDS = *--SRC_WORDS;
            *--DST_WORDS = *--SRC_WORDS;
            *--DST_WORDS = *--SRC_WORDS;
        } while (--loops != 0);
    }

    loops = (count & 31) >> 2;
    if (loops != 0) {
        do {
            *--DST_WORDS = *--SRC_WORDS;
        } while (--loops != 0);
    }

    count &= 3;
    if (count != 0) {
        do {
            *--DST_BYTES = *--SRC_BYTES;
        } while (--count != 0);
    }
}
