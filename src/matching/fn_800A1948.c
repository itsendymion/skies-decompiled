typedef unsigned int u32;
typedef unsigned char u8;

typedef struct CameraAnglesCopyMaskedGlobals {
    char pad_0[0x1c];
    u32 field_1c;
    u32 field_20;
    char pad_24[0x10];
    u32 field_34;
} CameraAnglesCopyMaskedGlobals;

extern CameraAnglesCopyMaskedGlobals live_camera;

/* Copies the mask-selected words +0x1C, +0x20 and +0x34 of the reference
 * record live_camera into out[0..2] (mask bits 1, 2, 4). */
void camera_angles_copy_masked(void *unused, u32 *out, u32 flags) {
    u8 byte_flags = flags;

    if (flags & 1) {
        out[0] = live_camera.field_1c;
    }

    if (byte_flags & 2) {
        out[1] = live_camera.field_20;
    }

    if (byte_flags & 4) {
        out[2] = live_camera.field_34;
    }
}
