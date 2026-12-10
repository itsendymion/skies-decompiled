typedef unsigned int u32;
typedef signed short s16;
typedef unsigned char u8;

void* words_copy_block(u8* d, u8* s, u32 count) {
    u32 offset;

    if (((u32)s & 3) == (offset = (u32)d & 3)) {
        count -= offset;
        if (offset & 1) {
            *d++ = *s++;
        }
        if (offset & 2) {
            *(s16*)d = *(s16*)s;
            d += 2;
            s += 2;
        }
        while (count >= 4) {
            *(u32*)d = *(u32*)s;
            s += 4;
            d += 4;
            count -= 4;
        }
        if (count & 2) {
            *(s16*)d = *(s16*)s;
            d += 2;
            s += 2;
        }
        if (count & 1) {
            *d++ = *s;
        }
        return d;
    }

    while (count--) {
        *d++ = *s++;
    }
    return d;
}
