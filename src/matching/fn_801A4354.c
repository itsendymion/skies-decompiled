typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
extern u8 game_progress[], party_route[], character_records[], ship_presets[],
    field_persistent_state[], event_flag_bits[], script_byte_variables[];
extern const char restored_name_text[1];
extern float saved_pose_coords[6];
extern int saved_pose_values[6], saved_pose_valid[2], field_stage_requested;
extern s16 saved_pose_floors[2];
extern void play_time_set(void *);
extern void words_copy_block(void *, const void *, int);
extern void fn_8025F120(void *, const void *);
extern void flags_clear_not_kept_by_save(void), party_refresh_summary(void), ship_stats_selectors_apply_shared(void), script_set_variable15(int);
void save_restore_game_from_image(u8 *state) {
    int i;
    play_time_set(*(void **)(state + 0x31EC));
    words_copy_block(game_progress, state + 0x10, 0x16A0);
    *(int *)(party_route + 0) = *(int *)(party_route + 4) = *(int *)(state + 0x16B0);
    party_route[8] = state[0x16B4];
    for (i = 0; i < 6; i++)
        fn_8025F120(game_progress + i * 0x5C, character_records + i * 0x98);
    if (*(s8 *)(game_progress + 0x1568) >= 0)
        fn_8025F120(game_progress + 0x156A,
                    ship_presets + *(s8 *)(game_progress + 0x1568) * 0x64);
    fn_8025F120(game_progress + 0x331, restored_name_text);
    *(float *)(field_persistent_state + 0x38) = *(float *)(state + 0x16E8);
    *(float *)(field_persistent_state + 0x3C) = *(float *)(state + 0x16EC);
    *(float *)(field_persistent_state + 0x40) = *(float *)(state + 0x16F0);
    *(int *)(field_persistent_state + 0x44) = *(int *)(state + 0x16F4);
    *(int *)(field_persistent_state + 0x48) = *(int *)(state + 0x16F8);
    *(int *)(field_persistent_state + 0x4C) = *(int *)(state + 0x16FC);
    *(float *)(field_persistent_state + 0x54) = *(float *)(state + 0x1704);
    *(float *)(field_persistent_state + 0x58) = *(float *)(state + 0x1708);
    *(float *)(field_persistent_state + 0x5C) = *(float *)(state + 0x170C);
    *(int *)(field_persistent_state + 0x60) = *(int *)(state + 0x1710);
    *(int *)(field_persistent_state + 0x64) = *(int *)(state + 0x1714);
    *(int *)(field_persistent_state + 0x68) = *(int *)(state + 0x1718);
    saved_pose_valid[0] = 1;
    saved_pose_coords[0] = *(float *)(state + 0x16E8);
    saved_pose_coords[1] = *(float *)(state + 0x16EC);
    saved_pose_coords[2] = *(float *)(state + 0x16F0);
    saved_pose_values[0] = *(int *)(state + 0x16F4);
    saved_pose_values[1] = *(int *)(state + 0x16F8);
    saved_pose_values[2] = *(int *)(state + 0x16FC);
    saved_pose_floors[0] = *(s16 *)(state + 0x1700);
    saved_pose_valid[1] = 1;
    saved_pose_coords[3] = *(float *)(state + 0x1704);
    saved_pose_coords[4] = *(float *)(state + 0x1708);
    saved_pose_coords[5] = *(float *)(state + 0x170C);
    saved_pose_values[3] = *(int *)(state + 0x1710);
    saved_pose_values[4] = *(int *)(state + 0x1714);
    saved_pose_values[5] = *(int *)(state + 0x1718);
    saved_pose_floors[1] = *(s16 *)(state + 0x171C);
    words_copy_block(event_flag_bits, state + 0x2370, 0xD58);
    words_copy_block(script_byte_variables, state + 0x30C8, 0x120);
    flags_clear_not_kept_by_save();
    party_refresh_summary();
    ship_stats_selectors_apply_shared();
    field_stage_requested = 1;
    script_set_variable15(20000);
}
