typedef float f32;
typedef signed int s32;

typedef struct {
    char pad[0x4c];
    s32 count; /* FOV ease: steps left (-1 = off), then current and target */
    f32 field_50;
    f32 field_54;
} CameraEaseFieldOfViewState;

extern CameraEaseFieldOfViewState live_camera;
extern f32 camera_field_of_view;

/* Start a field-of-view ease from the current FOV to value over count
 * frames (consumed by camera_dispatch_and_update); count <= 0 cancels any ease. */
void camera_ease_field_of_view(s32 count, f32 value) {
    if (count > 0) {
        f32 field_50 = camera_field_of_view;
        CameraEaseFieldOfViewState *state = &live_camera;

        state->count = count;
        state->field_50 = field_50;
        state->field_54 = value;
    } else {
        live_camera.count = -1; /* stop easing */
    }
}
