typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;

extern s32 ninja_chunk_length_words(s32 kind);

void* ninja_find_first_chunk(void* input, s16 target) {
    s32 kind;
    s16* node;

    node = input;
    if (node == 0) {
        return 0;
    }

    while (1) {
        s32 count;
        s32 step;

        kind = node[0] & 0xFF;
        if (target == kind) {
            return node;
        }

        node++;
        step = ninja_chunk_length_words(kind);
        if (step >= 0) {
            count = node[0];
            node++;
        } else {
            count = (u16)step;
        }

        node += count;
        if (kind == 0xFF) {
            return 0;
        }
    }
}
