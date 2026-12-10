typedef unsigned char u8;
typedef unsigned int u32;

extern u8 battle_state[];

void arena_free_list0_clone(void *arg0);

/*
 * "ZOOM SCREEN" task callback: free the payload's +0x4C block and
 * finish (done flag 0x40, pending count -1).
 */
void battle_command_zoom_screen_task(u8 *arg0) {
    u32 *counter;

    arena_free_list0_clone(*(void **)(*(u8 **)(arg0 + 0x24) + 0x4C));
    arg0[0x18] |= 0x40;
    counter = (u32 *)(battle_state + 0x1C4);
    *counter -= 1;
}
