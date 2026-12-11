typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraKind12SetupChild {
    u8 pad0[0x14];
    s16 flags;
} CameraKind12SetupChild;

typedef struct CameraKind12SetupFlags {
    u8 pad0[0x2];
    s16 flags;
} CameraKind12SetupFlags;

typedef struct CameraKind12SetupObject {
    u8 pad0[0x2];
    s16 flags;
    s16 state;
    s16 state2;
    u8 pad8[0x4];
    f32 base_x;
    f32 base_y;
    f32 base_z;
    u8 pad18[0xc];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    f32 control_x;
    f32 control_y;
    f32 control_z;
    u8 pad3c[0x10];
    f32 output_x;
    f32 output_y;
    f32 output_z;
    u8 pad58[0x18];
    u32 zero0;
    u32 zero1;
    u32 zero2;
    u8 pad7c[0x18];
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 padac[0x30];
    f32 tail;
    u32 length;
    s16 duration;
    u8 pade6[0x22];
    CameraKind12SetupChild *child;
} CameraKind12SetupObject;

extern const f32 lbl_80348B58;
extern const f32 lbl_80348BC8;
extern const f32 lbl_80348B84;
extern const f32 lbl_80348BA4;

#pragma fp_contract on
void camera_kind12_setup(CameraKind12SetupObject *obj, CameraKind12SetupFlags *arg1) {
    CameraKind12SetupChild *child = obj->child;
    s16 state;

    if (child != 0) {
        s16 flags = child->flags;
        child->flags = flags | (s16)0x8000;
    }

    if ((arg1->flags & 4) == 0) {
        f32 control_x;
        f32 control_y;
        control_x = lbl_80348B58;
        control_y = lbl_80348BC8;
        obj->control_x = control_x;
        obj->control_y = control_y;
        obj->control_z = lbl_80348B84;
    }

    state = 2;
    obj->position_x = obj->base_x + obj->scale_x * obj->control_y;
    obj->position_y = obj->base_y + obj->scale_y * obj->control_y;
    obj->position_z = obj->base_z + obj->scale_z * obj->control_y;
    obj->output_x = obj->position_x + obj->velocity_x * obj->control_z;
    obj->output_y = obj->position_y + obj->velocity_y * obj->control_z;
    obj->output_z = obj->position_z + obj->velocity_z * obj->control_z;

    obj->zero2 = 0;
    obj->zero1 = 0;
    obj->zero0 = 0;

    if ((obj->flags & 1) != 0) {
        state = 1;
    }
    obj->state = state;
    obj->state2 = 1;
    obj->tail = lbl_80348BA4;
    obj->length = 0x100;
    obj->duration = 0x78;
}
#pragma fp_contract reset
