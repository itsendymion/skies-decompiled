typedef unsigned char u8;

typedef struct SpriteFileReleaseTableState {
    u8 pad_00[8];
    void *status_08;
    void *resource_0C;
} SpriteFileReleaseTableState;

extern void arena_free_list0_clone(void *resource);

void sprite_file_release_table(SpriteFileReleaseTableState *state) {
    if (state->status_08 != 0) {
        state->status_08 = 0;
    }
    if (state->resource_0C != 0) {
        arena_free_list0_clone(state->resource_0C);
        state->resource_0C = 0;
    }
}
