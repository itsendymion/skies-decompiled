typedef unsigned char u8;

typedef struct Fn801CABE4Record {
    u8 bytes_00[0x28];
} Fn801CABE4Record;

extern Fn801CABE4Record draw_context_stack[];
extern int draw_context_depth;

extern void block_copy_words(void *destination, const void *source, int count);

void draw_context_copy_current(void *destination) {
    block_copy_words(destination, &draw_context_stack[draw_context_depth], 10);
}
