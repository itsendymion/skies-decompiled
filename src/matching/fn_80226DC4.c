typedef signed int s32;
typedef unsigned int u32;

typedef struct CaptureReleaseTextureNode { u32 id_00; } CaptureReleaseTextureNode;
typedef struct CaptureReleaseTextureLookahead {
    char pad_00[0x0C];
    CaptureReleaseTextureNode *node_0c;
} CaptureReleaseTextureLookahead;
typedef struct CaptureReleaseTextureState { char pad_00[0x08]; s32 field_08; } CaptureReleaseTextureState;

extern CaptureReleaseTextureLookahead *texture_cache_records;
extern s32 texture_cache_found_index;
extern s32 render_texture_live_count;
extern CaptureReleaseTextureState capture_texture;
extern s32 render_texture_free_slot_image(CaptureReleaseTextureLookahead *entry);
extern void texture_cache_clear_record(CaptureReleaseTextureLookahead *entry);

void capture_release_texture(void) {
    CaptureReleaseTextureLookahead *entry = texture_cache_records;
    s32 i;

    for (i = 0; i < 0x400;
         entry = (CaptureReleaseTextureLookahead *)((char *)entry + 0x18), i++) {
        CaptureReleaseTextureNode *node = entry->node_0c;
        if (node != 0 && node->id_00 == 0x1869E) {
            texture_cache_found_index = i;
            goto found;
        }
    }

    entry = 0;
found:
    if (entry != 0 && render_texture_free_slot_image(entry) == 1) {
        texture_cache_clear_record(entry);
        capture_texture.field_08 = 0;
        if (render_texture_live_count == texture_cache_found_index + 1) {
            render_texture_live_count--;
        }
    }
}
