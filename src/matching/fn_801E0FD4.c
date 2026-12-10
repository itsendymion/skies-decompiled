typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

void* words_clear_block(void* destination, int size) {
    u8* p = destination;
    u32 count = (u32)size;
    count -= (u32)p & 3;
    if ((u32)p & 1) { *p++ = 0; }
    if ((u32)p & 2) { *(u16*)p = 0; p += 2; }
    while (count >= 4) { *(u32*)p = 0; p += 4; count -= 4; }
    if (count & 2) { *(u16*)p = 0; p += 2; }
    if (count & 1) { *p++ = 0; }
    return p;
}
