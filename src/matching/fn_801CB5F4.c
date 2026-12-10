typedef signed short s16;
typedef unsigned short u16;

extern int ninja_chunk_length_words(int code);

s16 *ninja_find_chunk_in_range(s16 *cursor, s16 minimum, s16 maximum) {
    if (cursor == 0) {
        return 0;
    }

    for (;;) {
        int code = *cursor & 0xFF;
        int count;

        if (minimum <= code && maximum >= code) {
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
            return 0;
        }
    }
}
