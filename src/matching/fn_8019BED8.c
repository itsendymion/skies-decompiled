typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct GroundTriggerSetupPayload {
    s32 field_00;
    u8 pad_04[0x20];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
} GroundTriggerSetupPayload;

typedef struct GroundTriggerSetupResource {
    u8 pad_00[4];
    u32 field_04;
    u8 pad_08[8];
    GroundTriggerSetupPayload *payload_10;
} GroundTriggerSetupResource;

typedef struct GroundTriggerSetupState {
    u8 pad_00[0x19];
    u8 state_19;
} GroundTriggerSetupState;

typedef struct GroundTriggerSetupOwner {
    u8 pad_00[0x38];
    f32 field_38;
    u8 pad_3C[4];
    f32 field_40;
    u8 pad_44[4];
    s32 field_48;
    u8 pad_4C[0x10C];
    Vec3 vector_158;
    u8 pad_164[0x54];
    void *collision_1B8;
    u8 pad_1BC[0x50];
    s32 field_20C;
    s32 field_210;
    u8 pad_214[0x38];
    f32 field_24C;
    f32 field_250;
    f32 field_254;
    f32 field_258;
} GroundTriggerSetupOwner;

extern const f32 lbl_8034B5A8;
extern const f32 lbl_8034B5AC;
extern const f32 lbl_8034B5B0;
extern const f32 lbl_8034B5B4;
extern const f32 lbl_8034B5B8;
extern const double lbl_8034B5C0;

extern void *ground_probe_state_new(s32 first, s32 second, s32 third);
extern void matrix_transform_point(Vec3 *destination, const Vec3 *source,
                        s32 transform);

void ground_trigger_setup(GroundTriggerSetupState *state, GroundTriggerSetupOwner *owner) {
    GroundTriggerSetupResource *resource;
    GroundTriggerSetupPayload *payload;
    s32 type;
    s32 mode;

    state->state_19 = 5;
    resource = *(GroundTriggerSetupResource **)((u8 *)owner + 0x1C8);
    if (resource == 0) {
        return;
    }

    owner->collision_1B8 = ground_probe_state_new(0xFFFF, (u16)resource->field_04, 2);
    if (owner->collision_1B8 == 0) {
        return;
    }

    payload = resource->payload_10;
    if (payload == 0) {
        return;
    }
    type = payload->field_00;
    if (type <= 10) {
        return;
    }

    owner->field_20C = payload->field_24;
    mode = payload->field_28;
    owner->field_210 = mode;
    if (mode == 0) {
        if ((u32)type != 15) {
            return;
        }
        if (payload->field_34 > payload->field_38) {
            owner->field_24C = lbl_8034B5AC * (f32)payload->field_2C;
            owner->field_250 = lbl_8034B5AC * (f32)payload->field_30;
            owner->field_254 = lbl_8034B5B0 * (f32)payload->field_34;
            owner->field_258 = lbl_8034B5B0 * (f32)payload->field_38;
            owner->field_48 = (s32)(lbl_8034B5B4 *
                                    (lbl_8034B5B0 * (f32)payload->field_3C));
            owner->vector_158.y = lbl_8034B5B8;
            owner->vector_158.x = lbl_8034B5B8;
            owner->vector_158.z = -owner->field_24C;
            matrix_transform_point(&owner->vector_158, &owner->vector_158,
                        owner->field_48);
            state->state_19 = 3;
        }
        return;
    }

    if (mode != 1) {
        return;
    }
    if ((u32)type != 16) {
        return;
    }
    if (payload->field_34 > payload->field_38) {
        owner->field_24C = lbl_8034B5AC * (f32)payload->field_2C;
        owner->field_250 = lbl_8034B5AC * (f32)payload->field_30;
        owner->field_254 = lbl_8034B5B0 * (f32)payload->field_34;
        owner->field_258 = lbl_8034B5B0 * (f32)payload->field_38;
        owner->field_38 = lbl_8034B5B0 * (f32)payload->field_3C;
        owner->field_40 = lbl_8034B5B0 * (f32)payload->field_40;
        owner->vector_158.y = lbl_8034B5B8;
        state->state_19 = 4;
    }
}
