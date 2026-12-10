typedef signed int s32;

extern void battle_camera_proximity_speed_limit(s32 arg0, s32 arg1, s32 arg2);

/* Speed limit near actors, overwrite mode (battle_camera_proximity_speed_limit mode 0). */
void battle_actors_limit_speed_overwrite(s32 arg0, s32 arg1) {
    battle_camera_proximity_speed_limit(arg0, arg1, 0);
}
