typedef unsigned char u8;

typedef struct SpriteFileReleaseState {
    u8 pad_00[8];
    void *status_08;
    void *optional_0C;
    void *resource_10;
} SpriteFileReleaseState;

extern void arena_free_list0_clone(void *resource);

void sprite_file_release(SpriteFileReleaseState *state) {
    if (state != 0) {
        if (state->status_08 != 0) {
            state->status_08 = 0;
        }
        if (state->optional_0C != 0) {
            arena_free_list0_clone(state->optional_0C);
            state->optional_0C = 0;
        }
        arena_free_list0_clone(state->resource_10);
        state->resource_10 = 0;
    }
}
