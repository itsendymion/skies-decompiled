typedef unsigned char u8;
typedef unsigned int u32;

void *__memrchr(const void *ptr, u32 value, u32 count) {
    u32 needle = value & 0xff;
    const u8 *cursor = (const u8 *)ptr + count;

    count++;
    while (--count != 0) {
        if (*--cursor == needle) {
            return (void *)cursor;
        }
    }

    return 0;
}
