typedef unsigned char u8;

typedef struct Fn801D6944State {
    u8 pad_00[8];
    void *status_08;
    void *resource_0C;
} Fn801D6944State;

extern void arena_free_list0_clone(void *resource);

void sprite_file_release_table(Fn801D6944State *state) {
    if (state->status_08 != 0) {
        state->status_08 = 0;
    }
    if (state->resource_0C != 0) {
        arena_free_list0_clone(state->resource_0C);
        state->resource_0C = 0;
    }
}
