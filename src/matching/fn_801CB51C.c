typedef signed short s16;
typedef unsigned short u16;

extern int ninja_chunk_length_words(int code);

s16 *ninja_find_chunk_after_first(s16 *cursor, s16 target) {
    int initial_code;
    int count;

    if (cursor == 0) {
        return 0;
    }

    initial_code = *cursor & 0xFF;
    cursor++;
    count = ninja_chunk_length_words(initial_code);
    if (count >= 0) {
        count = *cursor;
        cursor++;
    } else {
        count = (u16)count;
    }
    cursor += count;
    if (initial_code != 0xFF) {
        for (;;) {
            int code = *cursor & 0xFF;

            if (target == code) {
                return cursor;
            }

            cursor++;
            count = ninja_chunk_length_words(code);
            if (count >= 0) {
                count = *cursor;
                cursor++;
            } else {
                count = (u16)count;
            }
            cursor += count;

            if (code == 0xFF) {
                break;
            }
        }
    }

    return 0;
}
