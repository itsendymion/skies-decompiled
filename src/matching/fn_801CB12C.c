typedef signed int s32;
typedef unsigned short u16;

extern s32 ninja_vertex_stride_words(s32 arg0);

/*
 * Returns the first record of a packed stream whose kind has a
 * non-negative stride (skipping kind-0 headers), or null at the 0xFF
 * terminator or for a null stream.
 */
void *ninja_find_first_vertex_chunk(void *arg0) {
    s32 kind;
    void *node;
    void *next;
    s32 step;

    if (arg0 != 0) {
        goto nonnull;
    }

    return 0;

nonnull:
    node = arg0;
    while (1) {
        kind = ((u16 *)node)[1] & 0xFF;
        next = (char *)node + 4;
        step = ninja_vertex_stride_words(kind);

        if (step >= 0) {
            return node;
        }

        node = (char *)next + ((step & 0xFFFF) << 2);
        if (kind == 0xFF) {
            return 0;
        }
    }
}
