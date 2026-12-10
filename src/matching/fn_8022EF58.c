typedef signed short s16;

extern int chunk_edit_find_next_chunk(int type, void *object, s16 **current,
                       s16 **next, int forward, int arg5, int arg6);

void chunk_edit_set_texture_flags_list(void *object, int mode) {
    s16 *current;
    s16 *next;

    current = 0;
    if (chunk_edit_find_next_chunk(8, object, &current, &next, 1, 0, 0) != 0) {
        do {
            *current &= 0x0FFF;
            *current |= mode;
            current = next;
        } while (chunk_edit_find_next_chunk(8, object, &current, &next, 0, 0, 0) != 0);
    }
}
