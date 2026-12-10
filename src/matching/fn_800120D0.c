extern unsigned char battle_camera_globals[];
extern void battle_vector_copy_words(void* state, void* object);

/* Copies the three-word triple at battle_camera_globals + 0x64 (camera rotation
   published by battle_camera_apply_view_with_shake) into the caller buffer `object`. */
void battle_camera_copy_state_64(void* object) {
    battle_vector_copy_words(battle_camera_globals + 0x64, object);
}
