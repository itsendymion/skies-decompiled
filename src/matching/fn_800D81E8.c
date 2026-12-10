extern float lbl_80349564;
extern float lbl_80349534;
extern void capture_copy_frame(void);
extern void capture_draw_overlay(float first, float second);

/* Frame hook registered by encounter_scene_task_start (deferred_callback_register): reloads the screen
 * texture and draws the full-screen copy at depth -2.92, opacity 1.0. */
void encounter_scene_frame_hook(void) {
    capture_copy_frame();
    capture_draw_overlay(lbl_80349564, lbl_80349534);
}
