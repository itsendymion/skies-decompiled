typedef unsigned char u8;

typedef struct BattleMotionMatrixSuspendOrResumeNode {
    struct BattleMotionMatrixSuspendOrResumeNode *next;
    void *payload;
    char pad_08[4];
    u8 state;
} BattleMotionMatrixSuspendOrResumeNode;

extern BattleMotionMatrixSuspendOrResumeNode motion_matrix_list;

/* Toggles bit 0x80 of `state` on every GetMotMat list node
   (motion_matrix_list) whose payload matches; battle_motion_matrix_apply_for_handle only acts on states
   0 and 1, so the bit suspends or resumes the entry. Caller: battle_weapon_effect_controller_task. */
void battle_motion_matrix_suspend_or_resume(void *payload) {
    BattleMotionMatrixSuspendOrResumeNode *node;
    BattleMotionMatrixSuspendOrResumeNode *cursor = &motion_matrix_list;

    while ((node = cursor->next) != 0) {
        if (node->payload == payload) {
            node->state ^= 0x80;
        }

        if (cursor->next == 0) {
            return;
        }
        cursor = cursor->next;
    }
}
