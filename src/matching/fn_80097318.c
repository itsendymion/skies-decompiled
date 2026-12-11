typedef signed char s8;
typedef unsigned char u8;

typedef struct CameraRequestSetFlag0State {
    u8 value;
    u8 flags;
    u8 pad2[0xA];
} CameraRequestSetFlag0State;

extern CameraRequestSetFlag0State camera_request;

/* Sets (enabled != 0) or clears bit 0 of the camera request flags byte
 * (camera_request +1), which camera_apply_view_request copies into the camera state flags. */
void camera_request_set_flag0(s8 enabled) {
    if (enabled != 0) {
        camera_request.flags |= 1;
    } else {
        camera_request.flags &= (u8)~1;
    }
}
