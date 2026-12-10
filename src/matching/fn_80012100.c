extern float battle_camera_globals[];
extern void battle_vector_copy(float *src, float *dst);

/* Copies the vector at battle_camera_globals + 0x58 (camera target published by
   battle_camera_apply_view_with_shake) into arg0[0..2]. */
void battle_camera_copy_target(float *arg0) {
    battle_vector_copy(&battle_camera_globals[0x16], arg0);
}
