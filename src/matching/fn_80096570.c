typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraStateInitVector {
    f32 x;
    f32 y;
    f32 z;
} CameraStateInitVector;

typedef struct CameraStateInitPair {
    CameraStateInitVector a;
    f32 scale;
} CameraStateInitPair;

typedef struct CameraStateInitTemplate {
    CameraStateInitVector position;
    f32 scale_0C;
    f32 scale_10;
    f32 scale_14;
    f32 scale_18;
} CameraStateInitTemplate;

typedef struct CameraStateInitResource {
    void (*callback_00)(void *);
    u8 pad_04[0x0C];
    u16 mode_10;
    u16 kind_12;
    s16 flags_14;
    u8 pad_16[2];
    void *owner_18;
} CameraStateInitResource;

typedef struct CameraStateInitDefaults {
    u16 field_74;
    u16 field_76;
    f32 field_78;
    f32 field_7C;
    f32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8C;
    f32 field_90;
    f32 field_94;
    f32 field_98;
    f32 field_9C;
    f32 field_A0;
    u32 field_A4;
    u32 field_A8;
    u32 field_AC;
    u32 field_B0;
} CameraStateInitDefaults;

typedef struct CameraStateInitState {
    s16 mode_00;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    u8 pad_08[2];
    s16 field_0A;
    u8 pad_0C[0x58];
    u8 anchor_64[0x78];
    f32 field_DC;
    u32 field_E0;
    u16 field_E4;
    u8 pad_E6[6];
    u32 field_EC;
    u8 pad_F0[0x18];
    CameraStateInitResource *resource_108;
    u8 pad_10C[4];
    u32 field_110;
    u8 pad_114[8];
    u32 field_11C;
    u8 pad_120[8];
    CameraStateInitResource *marker_128;
    CameraStateInitDefaults defaults_12C;
    u8 flag_16C;
} CameraStateInitState;

typedef struct CameraStateInitObject {
    u8 pad_00[0x19];
    u8 state_19;
} CameraStateInitObject;

typedef struct CameraStateInitCameraRequest {
    u8 mode_00;
    u8 flag_01;
    u16 value_02;
    u8 pad_04[0x57];
    u8 flag_5B;
    u8 pad_5C[7];
    u8 flag_63;
    u8 pad_64[0x0C];
} CameraStateInitCameraRequest;

extern CameraStateInitDefaults camera_default_request;
extern s16 field_camera_init_state;
extern s8 field_stage_path[0x100];
extern const f32 lbl_80348B58;
extern const f32 lbl_80348BA4;

extern CameraStateInitResource *collision_list_new_sphere(CameraStateInitPair *pair);
extern CameraStateInitResource *collision_list_new_capsule(CameraStateInitTemplate *template);
extern void collision_sorted_node_insert(CameraStateInitResource *resource);
extern void collision_list_update_world(CameraStateInitResource *resource);
extern void camera_resource_callback(void *resource);

extern void camera_update_set_mode7(void);
extern void camera_follow_step(void);
extern void camera_kind2_update(void);
extern void camera_kind3_update(void);
extern void camera_kind4_update(void);
extern void camera_kind5_update(void);
extern void camera_kind6_update(void);
extern void camera_kind7_update_paths(void);
extern void camera_kind8_update(void);
extern void camera_kind9_update(void);
extern void camera_kind10_update(void);
extern void camera_kind11_update(void);
extern void camera_free_look_step(void);
extern void worldmap_flying_camera(void);
extern void camera_kind0_setup(void);
extern void camera_follow_setup(void);
extern void camera_kind2_setup(void);
extern void camera_kind3_setup(void);
extern void camera_kind4_setup(void);
extern void camera_kind5_setup(void);
extern void camera_kind6_setup(void);
extern void camera_kind7_setup(void);
extern void camera_kind8_setup(void);
extern void camera_kind9_setup(void);
extern void camera_kind10_setup(void);
extern void camera_kind11_setup(void);
extern void camera_kind12_setup(void);
extern void camera_kind13_setup(void);

/* The camera module's private data: the two widget templates, its two
 * per-mode camera handler tables (used by the module's other functions) and
 * the camera request record, translation-unit-local in retail (one section
 * base). */
static CameraStateInitPair camera_marker_sphere_template = { { 0.0f, 0.0f, 0.0f }, 4.0f };
static CameraStateInitTemplate lbl_802DFFE8 = { { 0.0f, -20.0f, 0.0f }, 0.0f, 5.0f, 0.0f, 5.0f };
static void (*field_camera_kind_updates[16])(void) = {
    camera_update_set_mode7, camera_follow_step, camera_kind2_update, camera_kind3_update, camera_kind4_update, camera_kind5_update,
    camera_kind6_update, camera_kind7_update_paths, camera_kind8_update, camera_kind9_update, camera_kind10_update, camera_kind11_update,
    camera_free_look_step, worldmap_flying_camera, camera_update_set_mode7, camera_update_set_mode7,
};
static void (*camera_kind_setup_handlers[16])(void) = {
    camera_kind0_setup, camera_follow_setup, camera_kind2_setup, camera_kind3_setup, camera_kind4_setup, camera_kind5_setup,
    camera_kind6_setup, camera_kind7_setup, camera_kind8_setup, camera_kind9_setup, camera_kind10_setup, camera_kind11_setup,
    camera_kind12_setup, camera_kind13_setup, camera_kind0_setup, 0,
};
static CameraStateInitCameraRequest camera_request = { 0xFF, 0, 0, { 0 }, 1, { 0 }, 1, { 0 } };

void camera_state_init(CameraStateInitObject *object, CameraStateInitState *state)
{
    s16 mode;

    state->marker_128 = collision_list_new_sphere(&camera_marker_sphere_template);
    state->marker_128->mode_10 = 0x2800;
    state->marker_128->kind_12 = 2;
    state->resource_108 = collision_list_new_capsule(&lbl_802DFFE8);
    state->resource_108->mode_10 = 0x2800;
    state->resource_108->kind_12 = 2;
    state->resource_108->owner_18 = state->anchor_64;
    state->resource_108->callback_00 = camera_resource_callback;
    collision_sorted_node_insert(state->resource_108);
    collision_list_update_world(state->resource_108);
    state->field_EC = 0;

    if (field_camera_init_state == 1) {
        mode = state->mode_00;
        switch (mode) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (state->resource_108 != 0) {
                state->resource_108->flags_14 |= 0x8000;
            }
            break;
        case 7:
            state->field_11C = 0;
            state->field_110 = 0;
            state->field_04 = 0;
            if (state->resource_108 != 0) {
                state->resource_108->flags_14 |= 0x8000;
            }
            break;
        }
        object->state_19 = 2;
    } else {
        state->resource_108->flags_14 = 0x8000;
        state->defaults_12C = camera_default_request;
        state->defaults_12C.field_74 = 3;
        state->defaults_12C.field_76 = 2;
        state->defaults_12C.field_98 = lbl_80348B58;
        state->defaults_12C.field_90 = lbl_80348B58;
        state->defaults_12C.field_94 = lbl_80348B58;
        state->defaults_12C.field_80 = lbl_80348B58;
        state->defaults_12C.field_8C = 0;
        state->defaults_12C.field_88 = 0;
        state->defaults_12C.field_84 = 0;
        state->defaults_12C.field_78 = lbl_80348B58;
        state->defaults_12C.field_7C = lbl_80348B58;
        state->field_04 = 0;
        state->field_06 = 0;
        state->field_DC = lbl_80348BA4;
        state->field_E0 = 0x100;
        state->field_E4 = 0x78;
        state->field_02 = 0;
        state->mode_00 = 0;
        state->field_0A = 0;
        if (field_stage_path[0] == 0) {
            camera_request.mode_00 = 0xE;
            camera_request.value_02 = 0;
            camera_request.flag_01 = 0;
        }
        object->state_19 = 1;
    }
    state->flag_16C = 0;
    field_camera_init_state = 2;
}
