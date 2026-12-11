typedef signed int s32;

extern void battle_camera_fade_characters_near_eye(s32 arg0, s32 arg1, s32 arg2);

/* Speed limit near actors, overwrite mode (battle_camera_fade_characters_near_eye mode 0). */
void battle_characters_set_fade_near_eye(s32 arg0, s32 arg1) {
    battle_camera_fade_characters_near_eye(arg0, arg1, 0);
}
