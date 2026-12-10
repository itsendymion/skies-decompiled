typedef unsigned char u8;
typedef signed int s32;

typedef struct Fn8022F0CCNode Fn8022F0CCNode;

struct Fn8022F0CCNode {
    char pad_00[0x2C];
    Fn8022F0CCNode *child_2c;
    Fn8022F0CCNode *sibling_30;
};

extern void chunk_edit_write_material_list(Fn8022F0CCNode *node, s32 value, u8 mode);

void chunk_edit_write_material_tree(Fn8022F0CCNode *node, s32 value, u8 mode) {
    chunk_edit_write_material_list(node, value, mode);

    if (node->child_2c != 0) {
        chunk_edit_write_material_tree(node->child_2c, value, mode);
    }
    if (node->sibling_30 != 0) {
        chunk_edit_write_material_tree(node->sibling_30, value, mode);
    }
}
