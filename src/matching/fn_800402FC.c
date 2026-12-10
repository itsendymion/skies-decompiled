typedef unsigned short u16;
typedef unsigned int u32;

extern void battle_motion_matrix_remove_by_node(void *arg0, void *arg1, u16 arg2);
extern void arena_free_list0_clone(void *arg0);

/*
 * Unregister a joint-attached matrix from `arg0`'s joint `arg1` and
 * free it (explicit-model form of battle_effect_attachment_matrix_free mode 2).
 */
void battle_effect_joint_matrix_free(void *arg0, u32 arg1, void **handle) {
    void *value = *handle;

    if (value != 0) {
        battle_motion_matrix_remove_by_node(value, arg0, (u16)arg1);
        arena_free_list0_clone(*handle);
    }
}
