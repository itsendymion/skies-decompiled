typedef unsigned int u32;
typedef unsigned char u8;

extern int deferred_arena_exists;
extern int deferred_sorting_on;
extern u8 *deferred_arena_size;
extern int deferred_list_recorded;
extern u8 *deferred_arena_used;
extern u8 *deferred_cursor;
extern short deferred_nodes_used;
extern int reset_in_progress;

extern void fn_8024DE18(void);
extern void fn_8024DE74(void);
extern void display_list_open_recording(void *destination, u32 length, int mode);
/* display_list_open_first_recording opens a display-list recording at `destination`; its second
   parameter is the buffer length (it reaches DCInvalidateRange with the
   destination), as fn_801CF248.c declares it. */
extern void display_list_open_first_recording(void *destination, void *length, int mode);
extern void draw_context_choose_layer_path(void);

void deferred_open_recording_mode3(void) {
    u8 *destination;
    u32 length;

    if (deferred_nodes_used < 0x400) {
        if (deferred_arena_size > deferred_arena_used &&
            deferred_arena_exists != 0 &&
            deferred_sorting_on != 0) {
            length = (u32)(deferred_arena_size - deferred_arena_used);
            destination = deferred_cursor;
            if (reset_in_progress != 0) {
                destination = 0;
            }

            if (destination != 0) {
                fn_8024DE18();
                if (deferred_list_recorded == 0) {
                    display_list_open_first_recording(destination, deferred_arena_size, 3);
                    deferred_list_recorded = 1;
                } else {
                    display_list_open_recording(destination, length, 3);
                }
                fn_8024DE74();
            } else {
                display_list_open_first_recording(destination, (void *)length, 3);
            }
            draw_context_choose_layer_path();
        }
    }
}
