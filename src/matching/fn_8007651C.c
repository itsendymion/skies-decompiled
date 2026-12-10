typedef struct fn_8007651C_Node {
    struct fn_8007651C_Node *next;
    void *payload;
    char pad_08[4];
    unsigned char state;
    char pad_0D[3];
} fn_8007651C_Node;

extern fn_8007651C_Node motion_matrix_list;
extern void *battle_motion_matrix;

extern void battle_motion_matrix_apply_for_handle(void *mapped);
extern void arena_free_list0_clone(fn_8007651C_Node *node);
extern void *arena_allocate_tracked(int size);
extern void motion_set_node_callback(void (*callback)(void *mapped));

/* Battle-start reset of the GetMotMat list (motion_matrix_list): empties it,
   installs battle_motion_matrix_apply_for_handle as the render-node callback and allocates the
   0x40-byte battle_motion_matrix. Caller: battle_start_reset_subsystems. */
void battle_motion_matrix_reset_list(void) {
    fn_8007651C_Node *head = &motion_matrix_list;
    fn_8007651C_Node *node = 0;

    head->next = node;

    /* `node` is 0 here, so this free loop never runs: old nodes are
       dropped, not freed (retail behaviour). */
    while (node != 0) {
        fn_8007651C_Node *next = node->next;
        arena_free_list0_clone(node);
        node = next;
    }

    motion_set_node_callback(battle_motion_matrix_apply_for_handle);
    battle_motion_matrix = arena_allocate_tracked(0x40);
}
