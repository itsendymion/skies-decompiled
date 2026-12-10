extern float battle_camera_globals[];
extern void battle_vector_copy(float *src, float *dst);

/* Copies the vector at battle_camera_globals + 0x4C (camera eye published by
   battle_camera_apply_view_with_shake) into arg0[0..2]. */
void battle_camera_copy_eye(float *arg0) {
    battle_vector_copy(&battle_camera_globals[0x13], arg0);
}
