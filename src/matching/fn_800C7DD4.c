typedef int s32;

extern s32 world_cell_preload_active;
extern s32 world_base_files_pending;

/* Returns 1 while board tile resources are pending: tile grid mode
 * (world_cell_preload_active == 1) or a positive pending base-model count. */
s32 board_tiles_pending(void) {
    if (world_cell_preload_active == 1 || world_base_files_pending > 0) {
        return 1;
    }
    return 0;
}
