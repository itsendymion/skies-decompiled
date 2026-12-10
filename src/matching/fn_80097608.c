typedef signed int s32;
typedef unsigned short u16;

typedef struct {
    unsigned char pad[0x12];
    u16 field_12;
} HalfwordRecord;

/* Callback of the camera's main resource (camera_state_init): true when the
 * record's halfword +0x12 equals 1. The first argument is unused. */
s32 camera_resource_callback(void *arg0, HalfwordRecord *arg1) {
    return arg1->field_12 == 1;
}
