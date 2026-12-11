typedef unsigned int u32;

typedef struct DrawContextPushRecord {
    u32 words[10];
} DrawContextPushRecord;

extern DrawContextPushRecord draw_context_stack[];
extern int draw_context_depth;

extern void block_copy_words(void *destination, const void *source, int word_count);
extern void draw_context_apply(DrawContextPushRecord *record);

int draw_context_push(const DrawContextPushRecord *source) {
    if (draw_context_depth < 31) {
        draw_context_depth++;
        block_copy_words(&draw_context_stack[draw_context_depth], source, 10);
        draw_context_apply(&draw_context_stack[draw_context_depth]);
        return 1;
    }
    return 0;
}
