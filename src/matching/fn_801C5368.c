extern void draw_context_pop(int value);
extern void draw_context_reapply_full(void);
extern void camera_restore_view(void);
extern void camera_capture_target(void);

/*
 * Pops the render state, applies the display preset, restores the live view
 * record camera_view from the saved 0x20-byte block camera_saved_view
 * (camera_restore_view) and captures the camera target.
 * Closing counterpart of menu_save_field_view.
 */
void menu_restore_field_view(void) {
    draw_context_pop(0);
    draw_context_reapply_full();
    camera_restore_view();
    camera_capture_target();
}
