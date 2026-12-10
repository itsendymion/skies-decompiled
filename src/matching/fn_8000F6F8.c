extern void battle_ninja_tree_apply_colour(void *root, int mask, void *value, int mode, int flags);

void ninja_tree_apply_value_forward(void *root, int mask, void *value, int mode, int flags) {
    battle_ninja_tree_apply_colour(root, mask, value, mode, flags);
}
