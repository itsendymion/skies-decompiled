typedef signed int s32;

typedef struct CacheState {
    char pad_0[0x44];
    void *resource;
} CacheState;

extern CacheState render_state_current;

s32 render_texture_select_list(void *resource) {
    render_state_current.resource = resource;
    return 1;
}
