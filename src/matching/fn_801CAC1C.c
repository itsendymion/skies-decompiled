typedef unsigned int u32;

typedef struct DrawContextPopRecord {
    u32 words[10];
} DrawContextPopRecord;

extern DrawContextPopRecord draw_context_stack[];
extern int draw_context_depth;

extern void block_copy_words(void *destination, const void *source, int word_count);

int draw_context_pop(DrawContextPopRecord *destination) {
    if (draw_context_depth > 0) {
        if (destination != 0) {
            block_copy_words(destination, &draw_context_stack[draw_context_depth], 10);
        }
        draw_context_depth--;
        return 1;
    }
    return 0;
}
