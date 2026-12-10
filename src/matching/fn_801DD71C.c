typedef unsigned char u8;
typedef unsigned int u32;

extern int matrix_stack_depth;
extern u8 matrix_stack_entries[];
extern void *memcpy(void *destination, const void *source, u32 size);

void matrix_stack_pop(void *destination) {
    if (matrix_stack_depth > 0) {
        matrix_stack_depth--;

        if (destination != 0) {
            memcpy(
                destination,
                matrix_stack_entries + matrix_stack_depth * 0x40,
                0x40
            );
        }
    }
}
