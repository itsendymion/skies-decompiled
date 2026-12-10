typedef unsigned char u8;
typedef unsigned int u32;

extern void battle_ninja_tree_apply_mask(u8 *node, u32 mask, u8 operation);

void ninja_tree_apply_mask_forward(u8 *node, u32 mask, u8 operation) {
    battle_ninja_tree_apply_mask(node, mask, operation);
}
