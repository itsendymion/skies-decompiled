typedef unsigned int u32;

typedef struct {
    char pad_00[0x10];
    float x;
    float y;
    float z;
    u32 a;
    u32 b;
    u32 c;
} CameraReferenceCopySource;

typedef struct {
    float x;
    float y;
    float z;
} CameraReferenceCopyVec3;

extern CameraReferenceCopySource live_camera;

/* Copies the reference position and its three angle words (16-bit masked)
   out of live_camera. */
void camera_reference_copy(CameraReferenceCopyVec3 *vec, u32 *out) {
    vec->x = live_camera.x;
    vec->y = live_camera.y;
    vec->z = live_camera.z;
    out[0] = live_camera.a & 0xFFFF;
    out[1] = live_camera.b & 0xFFFF;
    out[2] = live_camera.c & 0xFFFF;
}
