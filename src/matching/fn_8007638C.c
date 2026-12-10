typedef unsigned short u16;
extern void *ninja_tree_nth_node_preorder(void *, u16);
extern void battle_motion_matrix_delete(void *, void *);

/* Resolves the mapped handle through ninja_tree_nth_node_preorder(arg1, arg2) and removes
   the (arg0, handle) registrations through battle_motion_matrix_delete (bDelGetMotMat). */
void battle_motion_matrix_remove_by_node(void *arg0, void *arg1, u16 arg2) {
    void *temp = ninja_tree_nth_node_preorder(arg1, arg2);
    battle_motion_matrix_delete(arg0, temp);
}
