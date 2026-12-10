typedef unsigned char u8;
typedef unsigned int u32;

extern u8 battle_state[];

/*
 * "DEBUG FRAME" task callback: finish immediately (done flag 0x40,
 * pending count -1).
 */
void battle_command_debug_frame_task(u8 *arg0) {
    u32 *counter;

    arg0[0x18] |= 0x40;
    counter = (u32 *)(battle_state + 0x1C4);
    *counter -= 1;
}
