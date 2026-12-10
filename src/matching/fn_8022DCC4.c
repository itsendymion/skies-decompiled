typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Fn8022DCC4Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8022DCC4Vector;

typedef struct Fn8022DCC4Camera {
    u8 pad_00[0x08];
    f32 field_08;
    f32 field_0C;
    u8 pad_10[0x08];
    f32 field_18;
    u8 pad_1C[0x0C];
    f32 field_28;
    f32 field_2C;
} Fn8022DCC4Camera;

typedef struct Fn8022DCC4Input {
    s16 id_00;
    s16 type_02;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    s32 field_28;
    f32 field_2C;
    s32 field_30;
    s32 field_34;
    f32 field_38;
    s32 field_3C;
} Fn8022DCC4Input;

typedef struct Fn8022DCC4Current {
    s32 id_00;
    s32 type_04;
    Fn8022DCC4Vector *position_08;
    void *context_0C;
    f32 value_10;
} Fn8022DCC4Current;

typedef struct Fn8022DCC4Context {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} Fn8022DCC4Context;

typedef struct Fn8022DCC4State {
    u8 pad_00[0x34];
    s32 field_34;
    u8 pad_38[0x04];
    f32 field_3C;
    s32 field_40;
    f32 field_44;
    s32 field_48;
    s32 field_4C;
    f32 field_50;
    f32 field_54;
} Fn8022DCC4State;

typedef struct Fn8022DCC4Output {
    u8 pad_00[0x1A];
    s16 field_1A;
    u8 pad_1C[0x04];
} Fn8022DCC4Output;

/* The camera module's private saved state, held together in one section base
 * by retail (translation-unit-local objects). */
static Fn8022DCC4Output camera_saved_view;
static Fn8022DCC4Vector camera_request_position;
static u8 lbl_8031683C[0x18];
static Fn8022DCC4Input lbl_80316854;
static Fn8022DCC4Context lbl_80316894;
static Fn8022DCC4Vector lbl_803168A0;

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_8022DCC4_state(u32 which)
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
        return &lbl_80316854;
    }
    if (which == 4) {
        return &lbl_80316894;
    }
    return &lbl_803168A0;
}

extern Fn8022DCC4Camera camera_projection;
extern Fn8022DCC4Input camera_active_request;
extern Fn8022DCC4Input camera_default_request;
extern Fn8022DCC4Current camera_current_request;
extern Fn8022DCC4State live_camera;
extern Fn8022DCC4Context camera_request_zero_rotation;
extern Fn8022DCC4Vector camera_request_zero_position;
extern Fn8022DCC4Output camera_view;
extern f32 camera_field_of_view;

extern const f32 lbl_8034C6C8;
extern const f32 lbl_8034C6CC;
extern const f32 lbl_8034C6D0;
extern const f32 lbl_8034C6D4;
extern const f32 lbl_8034C6E0;
extern const f32 lbl_8034C6F0;
extern const f32 lbl_8034C6F4;
extern const f32 lbl_8034C6F8;
extern const f32 lbl_8034C6FC;
extern const f32 lbl_8034C700;
extern const f64 lbl_8034C708;
extern const f64 lbl_8034C710;
extern const f32 lbl_8034C720;
extern const f32 lbl_8034C724;
extern const f32 lbl_8034C728;
extern const f32 lbl_8034C72C;
extern const f32 lbl_8034C730;
extern const f32 lbl_8034C734;

extern void render_camera_set_defaults(void *output);
extern double fn_802629B0(double y, double x);
extern void view_set_projection_centre(Fn8022DCC4Camera *camera);
extern f32 render_math_angle_function(s32 angle);

static inline void fn_8022DCC4_reset_projection(void)
{
    f32 angle;
    f32 scaled;
    s32 quantized;

    camera_projection.field_18 = lbl_8034C6F0;
    camera_projection.field_28 = lbl_8034C6F4;
    camera_projection.field_2C = lbl_8034C6F8;
    camera_projection.field_08 = lbl_8034C6FC;
    camera_projection.field_0C = lbl_8034C700;

    angle = (f32)fn_802629B0(lbl_8034C708, lbl_8034C710);
    scaled = lbl_8034C6D4 * angle;
    quantized = (u16)((s32)scaled * 2);
    camera_field_of_view = lbl_8034C6D0 * quantized;

    view_set_projection_centre(&camera_projection);
    camera_view.field_1A = (s16)(lbl_8034C6C8 * camera_field_of_view);
}

void camera_reset_module(void)
{
    render_camera_set_defaults(&camera_view);

    fn_8022DCC4_reset_projection();

    if (camera_field_of_view != 60.0f) {
        camera_field_of_view = 60.0f;
        camera_projection.field_18 = (camera_projection.field_28 * lbl_8034C6CC) / render_math_angle_function((s32)lbl_8034C724);
        view_set_projection_centre(&camera_projection);
        camera_view.field_1A = (s16)lbl_8034C728;
    }

    camera_request_zero_position.x = 0.0f;
    camera_request_zero_position.y = 0.0f;
    camera_request_zero_position.z = 0.0f;
    camera_request_zero_rotation.field_00 = 0;
    camera_request_zero_rotation.field_04 = 0;
    camera_request_zero_rotation.field_08 = 0;
    camera_current_request.type_04 = 2;
    camera_current_request.id_00 = 5;
    camera_current_request.position_08 = &camera_request_zero_position;
    camera_current_request.context_0C = &camera_request_zero_rotation;
    camera_default_request.type_02 = 2;
    camera_default_request.id_00 = 5;
    camera_default_request.field_04 = 999.0f;
    camera_default_request.field_08 = 999.0f;
    camera_default_request.field_0C = 45.0f;
    camera_default_request.field_10 = 0xE71C;
    camera_default_request.field_14 = 0x8000;
    camera_default_request.field_18 = 0;
    camera_default_request.field_1C = 0.0f;
    camera_default_request.field_20 = 4.0f;
    camera_default_request.field_24 = 0.0f;
    camera_default_request.field_28 = 0;
    camera_default_request.field_2C = 60.0f;
    camera_default_request.field_30 = 0x8000;
    camera_default_request.field_34 = 0x8000;
    camera_default_request.field_38 = 0.0f;
    camera_default_request.field_3C = 0;
    camera_active_request = camera_default_request;
    lbl_803168A0.z = 0.0f;
    lbl_803168A0.y = 0.0f;
    lbl_803168A0.x = 0.0f;
    lbl_80316894.field_08 = 0;
    lbl_80316894.field_00 = 0;
    lbl_80316894.field_04 = 0;
    lbl_80316854 = camera_default_request;
    lbl_80316854.type_02 = 2;
    lbl_80316854.id_00 = 0;
    live_camera.field_34 = 0;
    live_camera.field_44 = 0.0f;
    live_camera.field_3C = 0.0f;
    live_camera.field_48 = 0;
    live_camera.field_40 = 0;
    live_camera.field_4C = -1;
    live_camera.field_54 = 60.0f;
    live_camera.field_50 = 60.0f;
}
