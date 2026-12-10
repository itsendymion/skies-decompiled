typedef unsigned int u32;

extern void *memset(void *dst, int value, u32 count);

void block_fill_bytes(void *dst, int value, int count) {
    if (count > 0) {
        memset(dst, (unsigned char)value, count);
    }
}
