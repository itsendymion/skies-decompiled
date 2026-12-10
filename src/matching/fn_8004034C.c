typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int battle_motion_matrix_push(void *payload, void *arg1, u16 arg2, u8 state);
extern void *arena_allocate_tracked(int size);

/*
 * Allocate a 0x40-byte matrix into *handle and register it on joint
 * `arg1` of model `arg0` (explicit-model form of battle_effect_attachment_matrix_create mode 2).
 */
void battle_effect_joint_matrix_create(void *arg0, u32 arg1, void **handle) {
    *handle = arena_allocate_tracked(0x40);
    battle_motion_matrix_push(*handle, arg0, (u16)arg1, 0);
}
