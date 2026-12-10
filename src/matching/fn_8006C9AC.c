typedef unsigned short u16;

extern void battle_ninja_tree_find_numbered_node(void *arg0, u16 arg1, u16 *index, void **out);

/* Returns the preorder node number `arg1` (0 = root) of an object tree linked
   by child +0x2C and sibling +0x30, or null. */
void *ninja_tree_nth_node_preorder(void *arg0, u16 arg1) {
    u16 index;
    void *out;

    index = 0;
    out = 0;
    battle_ninja_tree_find_numbered_node(arg0, arg1, &index, &out);

    return out;
}
