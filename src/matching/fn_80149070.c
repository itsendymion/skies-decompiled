typedef signed int s32;

extern void **ship_shared_table;

extern void ship_node_destroy_chain(void *obj);
extern void arena_free_list0_clone(void *obj);

typedef struct LoopClearState {
    s32 count;
    s32 offset;
} LoopClearState;

void ship_shared_table_release(void) {
    void *zero;
    LoopClearState state;

    state.count = 0;
    zero = (void *)state.count;
    state.offset = state.count;
    do {
        if (ship_shared_table != 0) {
            void *obj = *(void **)((char *)ship_shared_table + state.offset);
            if (obj != 0) {
                ship_node_destroy_chain(obj);
            }
            *(void **)((char *)ship_shared_table + state.offset) = zero;
        }
        state.count++;
        state.offset += 4;
    } while (state.count < 0x1F4);

    arena_free_list0_clone(ship_shared_table);
    ship_shared_table = zero;
}
