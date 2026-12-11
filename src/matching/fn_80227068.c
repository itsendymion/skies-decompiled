typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CaptureFindOrSetupTextureNode {
    u32 id;
} CaptureFindOrSetupTextureNode;

typedef struct CaptureFindOrSetupTextureEntry {
    char pad_00[0x0C];
    CaptureFindOrSetupTextureNode *node;
} CaptureFindOrSetupTextureEntry;

typedef struct CaptureFindOrSetupTextureState {
    char pad_00[0x08];
    CaptureFindOrSetupTextureEntry *entry;
} CaptureFindOrSetupTextureState;

typedef struct CaptureFindOrSetupTextureManager {
    CaptureFindOrSetupTextureState *state;
    s32 active;
} CaptureFindOrSetupTextureManager;

extern void *capture_file_name;
extern CaptureFindOrSetupTextureState capture_texture;
extern char capture_texture_descriptor[];
extern CaptureFindOrSetupTextureManager default_texture_list;
extern CaptureFindOrSetupTextureEntry *texture_cache_records;
extern s32 texture_cache_found_index;

extern s32 file_exists_on_disc(void *context);
extern void *file_load_whole(void *context);
extern void arena_free_list0_clone(void *handle);
extern s32 texture_cache_register_gvr(CaptureFindOrSetupTextureState *state, u32 id, void *handle);
extern void render_texture_fill_descriptor(void *descriptor, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void render_texture_fill_name(CaptureFindOrSetupTextureState *state, void *descriptor, u32 id, u32 flags);
extern CaptureFindOrSetupTextureEntry *texture_cache_create_empty(u32 id, u16 arg1, u16 arg2, u16 arg3);

s32 capture_find_or_setup_texture(s32 create_if_missing) {
    CaptureFindOrSetupTextureEntry *entry;
    void *context;
    void *handle;
    s32 index;
    s32 create;

    default_texture_list.state = &capture_texture;
    default_texture_list.active = 1;
    entry = texture_cache_records;

#pragma unroll 4
    for (index = 0; index < 0x400; index++) {
        CaptureFindOrSetupTextureNode *node = entry->node;
        if (node != 0 && node->id == 0x1869E) {
            texture_cache_found_index = index;
            goto found;
        }
        entry = (CaptureFindOrSetupTextureEntry *)((char *)entry + 0x18);
    }
    entry = 0;

found:
    create = 0;
    capture_texture.entry = entry;
    if (entry == 0) {
        if (create_if_missing == 0) {
            context = capture_file_name;
            if (file_exists_on_disc(context) != 0) {
                handle = file_load_whole(context);
                texture_cache_register_gvr(&capture_texture, 0x1869E, handle);
                if (handle != 0) {
                    arena_free_list0_clone(handle);
                }
            } else {
                create = 1;
            }
        } else {
            create = 1;
        }
    }

    if (create != 0) {
        render_texture_fill_descriptor(capture_texture_descriptor, 0, 4, 0x400, 0x200);
        render_texture_fill_name(&capture_texture, capture_texture_descriptor, 0x1869E, 0x08800000);
        capture_texture.entry = texture_cache_create_empty(0x1869E, 4, 0x400, 0x200);
        if (capture_texture.entry == 0) {
            return 0;
        }
    }

    return 1;
}
