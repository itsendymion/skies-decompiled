typedef unsigned char u8;

typedef struct fn_800763D0_Node {
    struct fn_800763D0_Node *next;
    void *payload;
    void *mapped;
    u8 state;
} fn_800763D0_Node;

extern fn_800763D0_Node motion_matrix_list;
extern char battle_motion_matrix_delete_error[];

extern void debug_print_compiled_out(char *msg, ...);
extern void arena_free_list0_clone(fn_800763D0_Node *node);

/* bDelGetMotMat (name from its error string battle_motion_matrix_delete_error): unlinks and
   frees every motion_matrix_list list node that matches both payload and mapped. */
void battle_motion_matrix_delete(void *payload, void *mapped) {
    fn_800763D0_Node *node;
    fn_800763D0_Node *cursor = &motion_matrix_list;

    if (cursor->next == 0) {
        /* Empty-list diagnostic; debug_print_compiled_out is an empty stub in retail. */
        debug_print_compiled_out(battle_motion_matrix_delete_error);
    }

    while ((node = cursor->next) != 0) {
        if (node->payload == payload && node->mapped == mapped) {
            cursor->next = node->next;
            /* After an unlink the cursor still advances, so the node that followed
               the removed one is never tested (retail behaviour). */
            arena_free_list0_clone(node);
        }

        if (cursor->next == 0) {
            return;
        }

        cursor = cursor->next;
    }
}
