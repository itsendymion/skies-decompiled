typedef signed int s32;
typedef unsigned int u32;

typedef struct TextureCacheResetAndFreeListNode {
    u32 state_00[0x0C];
    struct TextureCacheResetAndFreeListNode *next_30;
} TextureCacheResetAndFreeListNode;

extern s32 text_heap;
extern s32 texture_serial;
extern s32 loaded_texture_count;
extern TextureCacheResetAndFreeListNode *loaded_texture_list;
extern void heap_free(s32 heap, void *allocation);
extern void render_texture_release_all_slots(void);

void texture_cache_reset_and_free_list(void) {
    TextureCacheResetAndFreeListNode *node;

    render_texture_release_all_slots();
    if ((node = loaded_texture_list) != 0) {
        while (node != 0) {
            TextureCacheResetAndFreeListNode *next = node->next_30;
            heap_free(text_heap, node);
            node = next;
        }
        loaded_texture_list = 0;
    }

    loaded_texture_count = 0;
    texture_serial = 0x10000;
}
