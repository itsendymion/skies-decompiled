typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80226EFCNode {
    u32 id;
} Fn80226EFCNode;

typedef struct Fn80226EFCEntry {
    char pad_00[0x0C];
    Fn80226EFCNode *node;
} Fn80226EFCEntry;

typedef struct Fn80226EFCState {
    char pad_00[0x08];
    Fn80226EFCEntry *entry;
} Fn80226EFCState;

typedef struct Fn80226EFCManager {
    Fn80226EFCState *state;
    s32 active;
} Fn80226EFCManager;

extern void *capture_file_name;
extern Fn80226EFCState capture_texture;
extern Fn80226EFCManager default_texture_list;
extern Fn80226EFCEntry *texture_cache_records;
extern s32 texture_cache_found_index;

extern void *file_load_whole(void *arg0);
extern void arena_free_list0_clone(void *arg0);
extern s32 texture_cache_register_gvr(Fn80226EFCState *state, u32 id, void *arg2);
extern void render_texture_release_list(Fn80226EFCManager *manager);

s32 capture_reload_texture(void) {
    Fn80226EFCEntry *entry;
    void *handle;
    s32 index;
    s32 result = 0;

    default_texture_list.state = &capture_texture;
    default_texture_list.active = 1;

    handle = file_load_whole(capture_file_name);
    if (handle != 0) {
        entry = texture_cache_records;

#pragma unroll 4
        for (index = 0; index < 0x400; index++) {
            Fn80226EFCNode *node = entry->node;
            if (node != 0 && node->id == 0x1869E) {
                texture_cache_found_index = index;
                goto found;
            }
            entry = (Fn80226EFCEntry *)((char *)entry + 0x18);
        }
        entry = 0;

    found:
        capture_texture.entry = entry;
        if (entry != 0) {
            render_texture_release_list(&default_texture_list);
        }

        if (texture_cache_register_gvr(&capture_texture, 0x1869E, handle) == 1) {
            result = 1;
        }
        arena_free_list0_clone(handle);
    }

    return result;
}
