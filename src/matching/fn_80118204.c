typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Descriptor {
    u8 pad_00[0x18];
    f32 *field_18;
    u8 pad_1C[4];
    u32 *field_20;
    void *field_24;
    void *field_28;
} Descriptor;

typedef struct RouteObject {
    u8 pad_000[0x38];
    f32 position_038[3];
    u32 rotation_044[3];
    u8 pad_050[0x1BC - 0x50];
    Descriptor *descriptor_1BC;
    Descriptor *descriptor_1C0;
} RouteObject;

typedef struct RouteRuntime {
    u8 pad_00[0x84];
    u32 flags_84;
} RouteRuntime;

typedef struct ControllerRow {
    u8 pad_00[8];
    u32 flags_08;
} ControllerRow;

extern RouteRuntime event_flag_bits;
extern ControllerRow *pad_record_table[];
extern s32 player_climbing_flag;
extern s32 screen_fading;

extern s8 camera_kind_current(void);
extern s32 player_action_class(void);
extern s32 field_ship_nearest_target(s32 zero, RouteObject *source, Descriptor *descriptor);
extern void collision_list_update_world(Descriptor *descriptor);

s32 player_scan_touch_volumes(RouteObject *source)
{
    Descriptor *first_descriptor;
    Descriptor *second_descriptor;
    s32 result;

    if ((event_flag_bits.flags_84 & 0x80000000U) != 0) {
        goto done;
    }
    if (camera_kind_current() == 0x0C) {
        goto done;
    }
    if (screen_fading == 1) {
        goto done;
    }

    first_descriptor = source->descriptor_1BC;
    if (player_climbing_flag == 0) {
        first_descriptor->field_18 = source->position_038;
        first_descriptor->field_20 = source->rotation_044;
        first_descriptor->field_24 = 0;
        first_descriptor->field_28 = 0;
    } else {
        first_descriptor->field_18 = source->position_038;
        first_descriptor->field_20 = source->rotation_044;
        first_descriptor->field_24 = source->position_038 + 0x1F;
        first_descriptor->field_28 = source->position_038 + 0x22;
    }
    collision_list_update_world(first_descriptor);
    result = field_ship_nearest_target(0, source, first_descriptor);

    if ((pad_record_table[0]->flags_08 & 0x100) == 0) {
        goto done;
    }
    if (player_action_class() != 0) {
        goto done;
    }

    second_descriptor = source->descriptor_1C0;
    second_descriptor->field_18[0] = source->position_038[0];
    second_descriptor->field_18[1] = source->position_038[1];
    second_descriptor->field_18[2] = source->position_038[2];
    second_descriptor->field_20[0] = source->rotation_044[0];
    second_descriptor->field_20[1] = source->rotation_044[1];
    second_descriptor->field_20[2] = source->rotation_044[2];
    collision_list_update_world(second_descriptor);
    result |= field_ship_nearest_target(1, source, second_descriptor);

done:
    return result;
}
