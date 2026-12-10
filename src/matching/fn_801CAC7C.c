typedef unsigned int u32;

typedef struct Fn801CAC7CRecord {
    u32 words[10];
} Fn801CAC7CRecord;

extern Fn801CAC7CRecord draw_context_stack[];
extern int draw_context_depth;

extern void block_copy_words(void *destination, const void *source, int word_count);
extern void draw_context_apply(Fn801CAC7CRecord *record);

int draw_context_push(const Fn801CAC7CRecord *source) {
    if (draw_context_depth < 31) {
        draw_context_depth++;
        block_copy_words(&draw_context_stack[draw_context_depth], source, 10);
        draw_context_apply(&draw_context_stack[draw_context_depth]);
        return 1;
    }
    return 0;
}
