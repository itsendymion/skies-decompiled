typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn8022807CNode {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0C;
    u32 word_10;
    u32 word_14;
    u32 word_18;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
    u32 word_28;
    u32 word_2C;
    struct Fn8022807CNode *next;
} Fn8022807CNode;

extern int text_heap;
extern s32 loaded_texture_count;
extern Fn8022807CNode *loaded_texture_list;
extern void heap_free(int heap_index, void *allocation);

void texture_cache_free_loaded_list(void) {
    Fn8022807CNode *node;

    if ((node = loaded_texture_list) != 0) {
        while (node != 0) {
            Fn8022807CNode *next = node->next;
            heap_free(text_heap, node);
            node = next;
        }

        loaded_texture_count = 0;
        loaded_texture_list = 0;
    }
}
