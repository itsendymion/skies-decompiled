typedef unsigned char u8;
typedef signed int s32;

extern u8 matrix_stack_entries[][0x40];
extern s32 matrix_stack_depth;
extern char matrix_stack_push_message[];
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void debug_print_compiled_out(const char *format, ...);

void matrix_stack_push(const void *source)
{
    memcpy(matrix_stack_entries[matrix_stack_depth], source, 0x40);
    matrix_stack_depth++;
    if (matrix_stack_depth > 0x80) {
        debug_print_compiled_out(matrix_stack_push_message);
    }
}
