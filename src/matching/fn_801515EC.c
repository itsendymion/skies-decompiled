typedef unsigned char u8;
typedef unsigned int u32;

/* Clears word +0x168 of a camera state (ship_camera_push_pose_history, on entry change). */
void ship_camera_state_clear_word_168(u8 *arg0) {
    *(u32 *)(arg0 + 0x168) = 0;
}
