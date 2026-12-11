typedef unsigned char u8;
typedef signed int s32;

typedef struct ChunkEditWriteMaterialTreeNode ChunkEditWriteMaterialTreeNode;

struct ChunkEditWriteMaterialTreeNode {
    char pad_00[0x2C];
    ChunkEditWriteMaterialTreeNode *child_2c;
    ChunkEditWriteMaterialTreeNode *sibling_30;
};

extern void chunk_edit_write_material_list(ChunkEditWriteMaterialTreeNode *node, s32 value, u8 mode);

void chunk_edit_write_material_tree(ChunkEditWriteMaterialTreeNode *node, s32 value, u8 mode) {
    chunk_edit_write_material_list(node, value, mode);

    if (node->child_2c != 0) {
        chunk_edit_write_material_tree(node->child_2c, value, mode);
    }
    if (node->sibling_30 != 0) {
        chunk_edit_write_material_tree(node->sibling_30, value, mode);
    }
}
