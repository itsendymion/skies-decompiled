typedef unsigned int u32;
typedef signed short s16;

extern int chunk_edit_find_next_chunk(int kind, void *object,
                       u32 *cursor, u32 *next_cursor,
                       int first, int arg5, int arg6);

void chunk_edit_set_texture_flag_object(void *object, int value)
{
    u32 cursor;
    u32 next_cursor;

    cursor = 0;
    if (chunk_edit_find_next_chunk(8, object, &cursor, &next_cursor,
                    1, 0, 0) != 0) {
        do {
            cursor += 2;
            *(s16 *)cursor &= 0xEFFF;
            *(s16 *)cursor |= value;
            cursor = next_cursor;
        } while (chunk_edit_find_next_chunk(8, object, &cursor, &next_cursor,
                              0, 0, 0) != 0);
    }
}
