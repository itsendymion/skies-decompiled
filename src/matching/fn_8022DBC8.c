typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8022DBC8Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8022DBC8Vector;

typedef struct Fn8022DBC8Input {
    s16 id;
    s16 type;
    u8 pad_04[0x24];
    s32 field_28;
    f32 value_2C;
    u8 pad_30[0x10];
} Fn8022DBC8Input;

typedef struct Fn8022DBC8Current {
    s32 id;
    s32 type;
    Fn8022DBC8Vector *position;
    s32 *context;
    f32 value;
} Fn8022DBC8Current;

typedef struct Fn8022DBC8Source {
    u8 pad_00[0x10];
    Fn8022DBC8Vector position;
    s32 context[3];
    u8 pad_28[0x0C];
    s32 field_34;
} Fn8022DBC8Source;

typedef struct Fn8022DBC8Output {
    u8 pad_00[0x20];
} Fn8022DBC8Output;

/* The camera module's private saved state (translation-unit-local objects
 * addressed through one .bss section base, as in camera_reset_module's unit). */
static Fn8022DBC8Output camera_saved_view;
static Fn8022DBC8Vector camera_request_position;
static s32 lbl_8031683C[3];
static Fn8022DBC8Vector lbl_80316848;
static Fn8022DBC8Input lbl_80316854;
static s32 lbl_80316894[3];
static Fn8022DBC8Vector lbl_803168A0;

/* Matching-only emission-order aid: earlier functions of the retail unit
 * touch these objects first; the selector drops this helper's text. */
void *fn_8022DBC8_state(u32 which)
{
    if (which == 0) {
        return &camera_saved_view;
    }
    if (which == 1) {
        return &camera_request_position;
    }
    if (which == 2) {
        return lbl_8031683C;
    }
    if (which == 3) {
        return &lbl_80316848;
    }
    if (which == 4) {
        return &lbl_80316854;
    }
    if (which == 5) {
        return lbl_80316894;
    }
    return &lbl_803168A0;
}

extern Fn8022DBC8Input camera_capture_template;
extern Fn8022DBC8Input camera_active_request;
extern Fn8022DBC8Current camera_current_request;
extern Fn8022DBC8Source live_camera;
extern f32 camera_field_of_view;

extern void *memcpy(void *destination, const void *source, unsigned int size);

void camera_capture_target(void)
{
    s32 id;
    s32 type;

    lbl_80316848.x = live_camera.position.x;
    lbl_80316848.y = live_camera.position.y;
    lbl_80316848.z = live_camera.position.z;
    lbl_8031683C[0] = live_camera.context[0];
    lbl_8031683C[1] = live_camera.context[1];
    lbl_8031683C[2] = live_camera.context[2];
    camera_capture_template.field_28 = live_camera.field_34;
    camera_capture_template.value_2C = camera_field_of_view;
    id = camera_capture_template.id;
    type = camera_capture_template.type;
    if (camera_current_request.id > id) {
        camera_current_request.id = id;
        camera_current_request.type = type;
        camera_current_request.position = &lbl_80316848;
        camera_current_request.context = lbl_8031683C;
        camera_current_request.value = 0.0f;
        if (type >= 2) {
            memcpy(&camera_active_request, &camera_capture_template, sizeof(camera_active_request));
            camera_active_request.field_28 = -camera_active_request.field_28;
            camera_request_position.x = lbl_80316848.x;
            camera_request_position.y = lbl_80316848.y;
            camera_request_position.z = lbl_80316848.z;
        }
    }
}
