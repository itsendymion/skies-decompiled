typedef unsigned int u32;
typedef unsigned char u8;

void text_expand_glyph(u8 *dst, const u8 *src) {
    u32 total;

    total = 0;
    while (total < 0x120) {
        u32 i;
        u32 value;
        u32 count;

        count = src[1];
        i = 0;
        value = src[0];
        src += 2;
        while (i < count) {
            *dst = value;
            dst++;
            total++;
            i++;
        }
    }
}
