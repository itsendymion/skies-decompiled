typedef signed int s32;

extern s32 frame_loop_running;

s32 game_is_running(void) {
    return frame_loop_running;
}
