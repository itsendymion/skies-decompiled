typedef unsigned int u32;

extern int chunk_edit_find_next_chunk(int kind, void *object,
                       u32 *cursor, u32 *next_cursor,
                       int first, int arg5, int arg6);

int battle_ninja_count_texture_chunks(void *object)
{
    u32 next_cursor;
    u32 cursor;
    int count = 0;

    if (chunk_edit_find_next_chunk(8, object, &cursor, &next_cursor,
                    1, 0, 0) != 0) {
        count = 1;
        cursor = next_cursor;

        while (chunk_edit_find_next_chunk(8, object, &cursor, &next_cursor,
                           0, 0, 0) != 0) {
            cursor = next_cursor;
            count++;
        }
    }

    return count;
}
