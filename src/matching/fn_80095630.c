typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern void *free_look_delta_mode;
extern float free_look_deltas;

/* Publishes a 2D look delta and its enable value (0 or -1) for the
   free-look step camera_free_look_step. */
void camera_free_look_publish(Vec3 *src, void *value) {
    float *dst = &free_look_deltas;
    dst[0] = src->x;
    dst[1] = src->y;
    free_look_delta_mode = value;
}
