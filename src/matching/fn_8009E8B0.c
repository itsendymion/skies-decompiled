typedef unsigned char u8;

extern u8 slot_list_allocate_message[];
extern void *arena_allocate_counted_list0(int heap, unsigned int size);
extern void debug_print_compiled_out(const char *format, ...);

/* Allocates a slot list: an 8-byte header {slots, count} followed by
 * `count` pointers, from arena 1. Returns an uninitialised value when
 * `count <= 0`. */
void *slot_list_allocate(int count) {
    u8 *block;

    if (count > 0) {
        block = arena_allocate_counted_list0(1, count * 4 + 8);
        if (block == 0) {
            /* "Effect: Particle table get failed."; empty diagnostic. */
            debug_print_compiled_out((const char *)slot_list_allocate_message);
        }
        *(u8 **)block = block + 8;
    }

    return block;
}
