typedef signed short s16;
typedef signed int s32;

typedef struct Fn8022E964Node Fn8022E964Node;

struct Fn8022E964Node {
    char pad_00[0x2C];
    Fn8022E964Node *child_2c;
    Fn8022E964Node *sibling_30;
};

extern s32 chunk_edit_find_next_chunk(s32 type, void *object, s16 **current, s16 **next, s32 forward, s32 arg5, s32 arg6);

inline void chunk_edit_set_texture_flags_list(void *object, s32 mode) {
    s16 *current;
    s16 *next;

    current = 0;
    if (chunk_edit_find_next_chunk(8, object, &current, &next, 1, 0, 0) != 0) {
        do {
            *current &= 0x0FFF;
            *current |= mode;
            current = next;
        } while (chunk_edit_find_next_chunk(8, object, &current, &next, 0, 0, 0) != 0);
    }
}

void chunk_edit_set_texture_flags_tree(Fn8022E964Node *node, s32 mode) {
    chunk_edit_set_texture_flags_list(node, mode);

    if (node->child_2c != 0) {
        chunk_edit_set_texture_flags_tree(node->child_2c, mode);
    }
    if (node->sibling_30 != 0) {
        chunk_edit_set_texture_flags_tree(node->sibling_30, mode);
    }
}
