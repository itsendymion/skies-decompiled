extern unsigned int battle_debug_flags;
extern void battle_camera_request_mode11(void);

/* Runs battle_camera_request_mode11 (spawn the pending-flag task battle_camera_mode11_task) unless bit
   0x8000 of battle_debug_flags is set. */
void battle_pending_flag_task_start_unless_blocked(void) {
    if ((battle_debug_flags & 0x8000) == 0) {
        battle_camera_request_mode11();
    }
}
