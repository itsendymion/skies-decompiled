typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ChunkEditSetTextureFlagTreeNode ChunkEditSetTextureFlagTreeNode;

struct ChunkEditSetTextureFlagTreeNode {
    char pad_00[0x2C];
    ChunkEditSetTextureFlagTreeNode *child_2c;
    ChunkEditSetTextureFlagTreeNode *sibling_30;
};

extern s32 chunk_edit_find_next_chunk(s32 kind, void *object, u32 *cursor, u32 *next_cursor, s32 first, s32 arg5, s32 arg6);

inline void chunk_edit_set_texture_flag_object(void *object, s32 value) {
    u32 cursor;
    u32 next_cursor;

    cursor = 0;
    if (chunk_edit_find_next_chunk(8, object, &cursor, &next_cursor, 1, 0, 0) != 0) {
        do {
            cursor += 2;
            *(s16 *)cursor &= 0xEFFF;
            *(s16 *)cursor |= value;
            cursor = next_cursor;
        } while (chunk_edit_find_next_chunk(8, object, &cursor, &next_cursor, 0, 0, 0) != 0);
    }
}

void chunk_edit_set_texture_flag_tree(ChunkEditSetTextureFlagTreeNode *node, s32 value) {
    chunk_edit_set_texture_flag_object(node, value);

    if (node->child_2c != 0) {
        chunk_edit_set_texture_flag_tree(node->child_2c, value);
    }
    if (node->sibling_30 != 0) {
        chunk_edit_set_texture_flag_tree(node->sibling_30, value);
    }
}
