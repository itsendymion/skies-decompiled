typedef unsigned char u8;
typedef unsigned int u32;

void bytes_clear(u8 *destination, u32 size)
{
    u32 i;

    for (i = 0; i < size; i++) {
        *destination++ = 0;
    }
}
