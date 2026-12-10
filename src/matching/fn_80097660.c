typedef signed short s16;

extern s16 camera_task_stopped;

/* Requests camera task shutdown: field_camera_task then forces its state to 0xFF. */
void camera_task_request_shutdown(void) {
    camera_task_stopped = 1;
}
