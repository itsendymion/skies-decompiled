typedef signed int s32;
typedef unsigned int u32;

typedef struct TextureCacheReleaseAllButCaptureChild {
    u32 field_00;
} TextureCacheReleaseAllButCaptureChild;

typedef struct TextureCacheReleaseAllButCaptureState {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    TextureCacheReleaseAllButCaptureChild *child_0C;
    s32 field_10;
    s32 field_14;
} TextureCacheReleaseAllButCaptureState;

typedef struct TextureCacheReleaseAllButCaptureListNode {
    unsigned char pad_00[0x30];
    struct TextureCacheReleaseAllButCaptureListNode *next_30;
} TextureCacheReleaseAllButCaptureListNode;

extern TextureCacheReleaseAllButCaptureState *texture_cache_records;
extern s32 text_heap;
extern s32 render_texture_live_count;
extern s32 texture_serial;
extern s32 loaded_texture_count;
extern TextureCacheReleaseAllButCaptureListNode *loaded_texture_list;

extern s32 render_texture_free_slot_image(TextureCacheReleaseAllButCaptureState *state);
extern void texture_cache_clear_record(TextureCacheReleaseAllButCaptureState *state);
extern void heap_free(s32 heap, void *allocation);

void texture_cache_release_all_but_capture(void) {
    u32 scratchWord = -0x10;
    s32 index = 0;
    TextureCacheReleaseAllButCaptureState *state = texture_cache_records;
    s32 last = -1;
    TextureCacheReleaseAllButCaptureListNode *node;

    do {
        TextureCacheReleaseAllButCaptureChild *child = state->child_0C;

        if (child != 0) {
            u32 value = child->field_00;

            if (value < scratchWord && value != 0x1869E) {
                if (render_texture_free_slot_image(state) == 1) {
                    texture_cache_clear_record(state);
                }
            } else {
                last = index;
            }
        }

        index++;
        state++;
    } while (index < 0x400);

    render_texture_live_count = last + 1;
    if ((node = loaded_texture_list) != 0) {
        while (node != 0) {
            scratchWord = (u32)node->next_30;
            heap_free(text_heap, node);
            node = (TextureCacheReleaseAllButCaptureListNode *)scratchWord;
        }
        loaded_texture_list = 0;
    }

    texture_serial = 0x10000;
    loaded_texture_count = 0;
}
