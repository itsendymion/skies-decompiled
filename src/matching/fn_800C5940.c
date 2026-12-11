typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CameraKind13SetupVec {
    float x;
    float y;
    float z;
} CameraKind13SetupVec;

typedef struct CameraKind13SetupStep {
    s32 first;
    s32 second;
} CameraKind13SetupStep;

extern const float lbl_803490C0;
extern const float lbl_803490C4;
extern const float lbl_803490C8;
extern const u16 worldmap_camera_view_steps[];
extern const CameraKind13SetupStep worldmap_view_angle_offsets[];

extern void camera_tracked_actor_pose(void *position, void *angles);
extern void rotation_length_vector(CameraKind13SetupVec *output, void *input, float angle);
extern void camera_motion_state_init(void *object, s32 first, s32 second);

static inline s32 fn_800C5940_find_kind(const u8 *config) {
    u32 value;
    const u16 *entry;
    s8 kind;
    s32 index;

    entry = worldmap_camera_view_steps;
    index = 0;
    kind = (s8)*(const u16 *)(config + 0x60);
    do {
        value = *entry;

        if ((value & 0xFF00) != 0xFF00) {
            if (kind == (s8)(value & 0xFF)) {
                break;
            }
        }
        index++;
        entry++;
    } while (index < 9);
    return index;
}

void camera_kind13_setup(u8 *object, u8 *config) {
    u8 *resource;
    CameraKind13SetupVec offset;
    s32 mode;
    u8 *target;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if ((*(s16 *)(config + 2) & 4) == 0) {
            *(float *)(object + 0x38) = lbl_803490C0;
            *(float *)(object + 0x30) = lbl_803490C0;
            *(float *)(object + 0x34) = lbl_803490C4;
        }

        if (*(s16 *)(config + 2) & 0x100) {
            *(float *)(object + 0xCC) = *(float *)(config + 0x54);
        } else {
            *(float *)(object + 0xCC) = lbl_803490C8;
        }

        if ((*(s16 *)(config + 2) & 0x1000) == 0) {
            *(s16 *)(object + 0xE6) = 4;
        } else {
            *(s16 *)(object + 0xE6) = fn_800C5940_find_kind(config);
        }
    }

    *(float *)(object + 0x24) =
        *(float *)(object + 0x0C) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0x10) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0x14) + *(float *)(object + 0x38);

    *(s16 *)(object + 0x8) = (s8)(worldmap_camera_view_steps[*(s16 *)(object + 0xE6)] & 0xFF);
    camera_tracked_actor_pose(object + 0x0C, object + 0x40);

    *(s32 *)(object + 0x3C) = *(s32 *)(object + 0x44);
    *(s32 *)(object + 0x40) = worldmap_view_angle_offsets[*(s16 *)(object + 0x8)].first;
    *(s32 *)(object + 0x44) += worldmap_view_angle_offsets[*(s16 *)(object + 0x8)].second;

    *(s32 *)(object + 0x70) = *(s32 *)(object + 0x40);
    *(s32 *)(object + 0x74) = *(s32 *)(object + 0x44);
    *(s32 *)(object + 0x78) = *(s32 *)(object + 0x48);

    rotation_length_vector(&offset, object + 0x70, -*(float *)(object + 0xCC));
    target = object;
    mode = 7;

    *(float *)(object + 0x4C) = *(float *)(object + 0x0C) + offset.x;
    *(float *)(object + 0x50) = *(float *)(object + 0x10) + offset.y;
    *(float *)(object + 0x54) = *(float *)(object + 0x14) + offset.z;

    *(float *)(object + 0x64) = *(float *)(object + 0x4C);
    *(float *)(object + 0x68) = *(float *)(object + 0x50);
    *(float *)(object + 0x6C) = *(float *)(object + 0x54);

    if ((*(s16 *)(object + 2) & 1) != 0) {
        mode = 6;
    }
    camera_motion_state_init(target, mode, 6);
}
