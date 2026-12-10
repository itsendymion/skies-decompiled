typedef signed int s32;

extern s32 world_base_files_pending;
extern void *world_base_file_data[2];
extern s32 world_cell_files_loaded;
extern s32 world_cell_preload_active;
extern void *world_cell_file_requests[6][7];

extern s32 file_request_is_complete(void *handle);
extern void *field_data_take_result(void *handle);
extern void *file_request_take_result(void *handle);

s32 world_cell_files_ready(void)
{
    s32 ready;
    s32 col;
    s32 row;
    s32 i;

    ready = 1;

    if (world_base_files_pending != 0) {
        for (i = 0; i < world_base_files_pending; i++) {
            if (file_request_is_complete(world_base_file_data[i]) == 0) {
                ready = 0;
            }
        }
        if (ready == 1) {
            for (i = 0; i < world_base_files_pending; i++) {
                world_base_file_data[i] = field_data_take_result(world_base_file_data[i]);
            }
            world_base_files_pending = 0;
        }
    }

    if (world_cell_preload_active == 1 && world_cell_files_loaded != 1) {
        for (row = 0; row < 6; row++) {
            for (col = 0; col < 7; col++) {
                if (world_cell_file_requests[row][col] != 0) {
                    /* Retail re-tests the handle: cmplwi r3,0; beq; beq (0x800C7EC4-0x800C7EC8). */
                    if (world_cell_file_requests[row][col] != 0 && file_request_is_complete(world_cell_file_requests[row][col]) == 0) {
                        ready = 0;
                    }
                }
            }
        }
        if (ready == 1) {
            for (row = 0; row < 6; row++) {
                for (col = 0; col < 7; col++) {
                    if (world_cell_file_requests[row][col] != 0) {
                        world_cell_file_requests[row][col] = file_request_take_result(world_cell_file_requests[row][col]);
                    }
                }
            }
            world_cell_files_loaded = 1;
        }
    }
    return ready;
}
