typedef signed short s16;

extern s16 field_camera_init_state;

/* Sets the camera selector to 1, which lets the idle camera task initialise
 * without a pending request (see field_camera_task). */
void camera_selector_set_idle(void) {
    field_camera_init_state = 1;
}
