typedef unsigned char u8;
typedef unsigned short u16;

typedef struct BattleMotionMatrixPushNode {
    struct BattleMotionMatrixPushNode *next;
    void *payload;
    void *mapped;
    u8 state;
} BattleMotionMatrixPushNode;

extern BattleMotionMatrixPushNode motion_matrix_list;
extern char battle_motion_matrix_add_error[];

extern void *ninja_tree_nth_node_preorder(void *arg0, u16 arg1);
extern void debug_print_compiled_out(char *msg, ...);
extern void *arena_allocate_counted_flagged_list0(int count, int size);

/* bAddGetMotMat (name from its error string battle_motion_matrix_add_error): allocates a
   0x10-byte node {next, payload, mapped, state} and pushes it at the head
   of the motion_matrix_list list. Always returns 1. */
int battle_motion_matrix_push(void *payload, void *arg1, u16 arg2, u8 state) {
    BattleMotionMatrixPushNode *node;
    BattleMotionMatrixPushNode *mapped = ninja_tree_nth_node_preorder(arg1, arg2);
    BattleMotionMatrixPushNode *head = &motion_matrix_list;

    /* The diagnostics are no-ops (debug_print_compiled_out is empty); execution continues. */
    if (payload == 0 || mapped == 0) {
        debug_print_compiled_out(battle_motion_matrix_add_error);
    }

    node = arena_allocate_counted_flagged_list0(1, 0x10);
    if (node == 0) {
        debug_print_compiled_out(battle_motion_matrix_add_error);
    }

    node->payload = payload;
    node->mapped = mapped;
    node->state = state;
    node->next = head->next;
    head->next = node;

    return 1;
}
