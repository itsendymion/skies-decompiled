typedef struct {
    void *inner;
} Unk801A41C0;

extern void arena_free_list0_clone(void *);

/* Frees the descriptor's data buffer (first word) if present; the pointer
 * is not cleared.
 */
void memory_card_free_descriptor_buffer(Unk801A41C0 *arg0) {
    void *inner = arg0->inner;

    if (inner != 0) {
        arena_free_list0_clone(inner);
    }
}
