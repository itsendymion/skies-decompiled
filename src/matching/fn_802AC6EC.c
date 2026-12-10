typedef unsigned int u32;

extern void *fn_8025C768(void *dst, const void *src, u32 count);

void *block_copy_words(void *dst, const void *src, u32 count) {
    return fn_8025C768(dst, src, count * 4);
}
