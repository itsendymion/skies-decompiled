typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

extern int chunk_edit_find_next_chunk(int kind, void *object,
                       u32 *cursor, u32 *next_cursor,
                       int first, int arg5, int arg6);

void chunk_edit_strip_header_bits(void *object, int value, u8 mode)
{
    u32 cursor;
    u32 next_cursor;
    int first = 1;

    cursor = 0;
    while (chunk_edit_find_next_chunk(0x40, object, &cursor, &next_cursor,
                       first, 0x40, 0x49) != 0) {
        switch (mode) {
        default:
            *(s16 *)cursor |= value;
            break;
        case 2:
            *(s16 *)cursor &= value;
            break;
        case 3:
            *(s16 *)cursor ^= value;
            break;
        }
        first = 0;
        cursor = next_cursor;
    }
}
