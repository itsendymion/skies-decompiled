typedef struct fn_800A363C_state {
    int field0;
    int field4;
    int field8;
    int fieldC;
    float field10;
    float field14;
    float field18;
    int field1C;
    int field20;
    int field24;
    float field28;
    int field2C;
} fn_800A363C_state;

extern fn_800A363C_state actor_pose_cache;
extern int actor_pose_cache_users;
extern float lbl_80348D70;

/* Clears the one-entry actor pose cache actor_pose_cache and its update counter
 * actor_pose_cache_users (attached_actor_pose inlines the same body). */
void actor_pose_cache_clear(void) {
    fn_800A363C_state *state = &actor_pose_cache;
    int zero = 0;
    float fzero = lbl_80348D70;

    state->field0 = zero;
    state->field4 = zero;
    state->fieldC = zero;
    state->field8 = zero;
    state->field18 = fzero;
    state->field14 = fzero;
    state->field10 = fzero;
    state->field24 = zero;
    state->field20 = zero;
    state->field1C = zero;
    state->field2C = zero;
    state->field28 = fzero;
    actor_pose_cache_users = zero;
}
