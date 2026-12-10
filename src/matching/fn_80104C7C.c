typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct MotionRecord {
    unsigned char pad_00[0x28];
    u32 count_28;
    u32 index_2C;
} MotionRecord;

typedef struct RouteController {
    unsigned char pad_00[0x10];
    MotionRecord *record_10;
} RouteController;

typedef struct RouteObject {
    unsigned char pad_00[0x1C8];
    RouteController *controller_1C8;
} RouteObject;

extern s32 route_parameter_count_at_least(RouteObject *route, u32 threshold);
extern const f32 lbl_80349B34;
extern const f32 lbl_80349B38;

void rising_particle_axis_velocity(RouteObject *route, Vec3f *output) {
    MotionRecord *record;
    u32 state;
    f32 value;

    if (route_parameter_count_at_least(route, 0xE) == 0) {
        return;
    }
    if (output == 0) {
        return;
    }

    output->x = lbl_80349B34;
    output->y = lbl_80349B34;
    output->z = lbl_80349B34;
    record = route->controller_1C8->record_10;
    value = (f32)record->count_28 / lbl_80349B38;
    state = record->index_2C + 1;

    switch (state) {
    case 0:
        break;
    case 1:
        output->x = value;
        break;
    case 2:
        output->x = -value;
        break;
    case 3:
        output->y = value;
        break;
    case 4:
        output->y = -value;
        break;
    case 5:
        output->z = value;
        break;
    case 6:
        output->z = -value;
        break;
    }
}
