extern void camera_reset_module(void);
extern void battle_camera_create_target_task(void);
extern void battle_light_registry_reset(void);
extern void battle_motion_matrix_reset_list(void);

/* Battle-start subsystem resets: camera module, global payload object,
   battle_light_registry_reset state block and the battle_motion_matrix_reset_list list (battle state 3). */
void battle_start_reset_subsystems(void) {
    /* Camera module reset. */
    camera_reset_module();
    battle_camera_create_target_task();
    battle_light_registry_reset();
    battle_motion_matrix_reset_list();
}
