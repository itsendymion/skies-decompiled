typedef unsigned char u8;

typedef struct BattleMotionMatrixApplyForHandleNode {
    struct BattleMotionMatrixApplyForHandleNode *next;
    void *matrix;
    void *mapped;
    u8 state;
} BattleMotionMatrixApplyForHandleNode;

extern BattleMotionMatrixApplyForHandleNode motion_matrix_list;
extern unsigned char battle_camera_globals[];
extern void *battle_motion_matrix;

extern void render_matrix_copy(void *source, void *destination);
extern int render_matrix_invert(void *matrix);
extern void render_matrix_copy_current_out(void *matrix);
extern void render_matrix_multiply(void *destination, void *source);

void battle_motion_matrix_apply_for_handle(void *mapped) {
    BattleMotionMatrixApplyForHandleNode *node = motion_matrix_list.next;

    while (node != 0) {
        if (mapped == node->mapped) {
            switch (node->state) {
            case 0:
                render_matrix_copy(node->matrix, battle_camera_globals);
                render_matrix_invert(node->matrix);
                render_matrix_copy_current_out(battle_motion_matrix);
                render_matrix_multiply(node->matrix, battle_motion_matrix);
                break;
            case 1:
                render_matrix_copy_current_out(node->matrix);
                break;
            }
        }

        node = node->next;
    }
}
