typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn802280D4Child {
    u32 field_00;
} Fn802280D4Child;

typedef struct Fn802280D4State {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    Fn802280D4Child *child_0C;
    s32 field_10;
    s32 field_14;
} Fn802280D4State;

typedef struct Fn802280D4ListNode {
    unsigned char pad_00[0x30];
    struct Fn802280D4ListNode *next_30;
} Fn802280D4ListNode;

extern Fn802280D4State *texture_cache_records;
extern s32 text_heap;
extern s32 render_texture_live_count;
extern s32 texture_serial;
extern s32 loaded_texture_count;
extern Fn802280D4ListNode *loaded_texture_list;

extern s32 render_texture_free_slot_image(Fn802280D4State *state);
extern void texture_cache_clear_record(Fn802280D4State *state);
extern void heap_free(s32 heap, void *allocation);

void texture_cache_release_all_but_capture(void) {
    u32 scratchWord = -0x10;
    s32 index = 0;
    Fn802280D4State *state = texture_cache_records;
    s32 last = -1;
    Fn802280D4ListNode *node;

    do {
        Fn802280D4Child *child = state->child_0C;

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
            node = (Fn802280D4ListNode *)scratchWord;
        }
        loaded_texture_list = 0;
    }

    texture_serial = 0x10000;
    loaded_texture_count = 0;
}
