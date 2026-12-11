typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CameraKind9SetupResource {
    u8 pad_00[0x14];
    s16 flags_14;
} CameraKind9SetupResource;

typedef struct CameraKind9SetupConfig {
    u8 pad_00[2];
    s16 flags_02;
    u8 pad_04[0x48];
    f32 spread_4C;
    f32 height_50;
} CameraKind9SetupConfig;

typedef struct CameraKind9SetupObject {
    u8 pad_00[2];
    s16 flags_02;
    u8 pad_04[8];
    Vec3f position_0C;
    u8 pad_18[0x0C];
    Vec3f front_24;
    u8 pad_30[0x1C];
    Vec3f corner_4C;
    u8 pad_58[0x0C];
    Vec3f back_64;
    u8 pad_70[0x24];
    Vec3f angles_94;
    Vec3f direction_A0;
    Vec3f base_AC;
    f32 spread_B8;
    f32 height_BC;
    u8 pad_C0[0x48];
    CameraKind9SetupResource *resource_108;
} CameraKind9SetupObject;

extern const f32 lbl_80349058;
extern const f32 lbl_80349068;
extern const f32 lbl_8034906C;
extern f32 lbl_80349078;
extern f32 lbl_8034907C;

extern void camera_basis_from_player(Vec3f *angles, Vec3f *direction);
extern void camera_motion_state_init(CameraKind9SetupObject *object, s32 first, s32 second);

#pragma fp_contract on
void camera_kind9_setup(CameraKind9SetupObject *object, CameraKind9SetupConfig *config) {
    CameraKind9SetupResource *resource;
    s32 mode;
    CameraKind9SetupObject *target;

    resource = object->resource_108;
    if (resource != 0) {
        resource->flags_14 |= 0x8000;
    }

    object->base_AC.x = object->position_0C.x;
    object->base_AC.y = object->position_0C.y;
    object->base_AC.z = object->position_0C.z;

    if ((object->flags_02 & 4) == 0) {
        if (config->flags_02 & 0x40) {
            object->spread_B8 = config->spread_4C;
        } else {
            object->spread_B8 = lbl_80349078;
        }

        if (config->flags_02 & 0x80) {
            object->height_BC = config->height_50;
        } else {
            object->height_BC = lbl_8034907C;
        }
    }

    camera_basis_from_player(&object->angles_94, &object->direction_A0);
    /* The final update call's object and mode are staged here, ahead of the
     * vector block, as retail does. */
    target = object;
    mode = 7;

    object->front_24.x = lbl_80349058 * object->direction_A0.x + object->base_AC.x;
    object->front_24.y = lbl_80349058 * object->direction_A0.y + object->base_AC.y;
    object->front_24.z = lbl_80349058 * object->direction_A0.z + object->base_AC.z;

    object->back_64.x = (lbl_80349068 * object->direction_A0.x + object->base_AC.x) -
                        lbl_8034906C * object->angles_94.x;
    object->back_64.y = (lbl_80349068 * object->direction_A0.y + object->base_AC.y) -
                        lbl_8034906C * object->angles_94.y;
    object->back_64.z = (lbl_80349068 * object->direction_A0.z + object->base_AC.z) -
                        lbl_8034906C * object->angles_94.z;

    object->corner_4C.x = object->back_64.x;
    object->corner_4C.y = object->back_64.y;
    object->corner_4C.z = object->back_64.z;

    if ((object->flags_02 & 1) != 0) {
        mode = 6;
    }
    camera_motion_state_init(target, mode, 6);
}
#pragma fp_contract reset
