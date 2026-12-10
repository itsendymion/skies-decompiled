typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct RouteMotionRecord {
    unsigned char pad_00[0x24];
    u32 field_24;
} RouteMotionRecord;

typedef struct RouteController {
    unsigned char pad_00[0x10];
    RouteMotionRecord *record_10;
    unsigned char pad_14[0x30];
    f32 field_44;
    f32 field_48;
    f32 field_4C;
} RouteController;

typedef struct RouteObject {
    unsigned char pad_00[0x38];
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    unsigned char pad_44[0x184];
    RouteController *controller_1C8;
} RouteObject;

extern const f32 lbl_80349B30;
extern const f32 lbl_80349B34;
extern const f32 lbl_80349B70;
extern const f32 lbl_80349B74;

extern s32 route_has_controller(RouteObject *route);
extern s32 route_parameter_count_at_least(RouteObject *route, u32 threshold);
extern s32 game_rand(void);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);

void route_random_point_near_home(RouteObject *route, Vec3f *output) {
    f32 x;
    f32 y;
    f32 z;
    f32 displacement;
    s32 angle;

    if (output == 0) {
        return;
    }

    output->x = lbl_80349B34;
    output->y = lbl_80349B34;
    output->z = lbl_80349B34;

    if (route == 0) {
        return;
    }

    if (route_has_controller(route) == 0) {
        x = route->field_38;
        y = route->field_3C;
        z = route->field_40;
    } else {
        x = route->controller_1C8->field_44;
        y = route->controller_1C8->field_48;
        z = route->controller_1C8->field_4C;
    }

    if (route_parameter_count_at_least(route, 0xC) == 0) {
        return;
    }

    displacement = (f32)route->controller_1C8->record_10->field_24;
    displacement *= lbl_80349B70 * (f32)game_rand();
    angle = (s32)(lbl_80349B30 *
                  (lbl_80349B74 *
                   (lbl_80349B70 * (f32)game_rand())));
    output->x = displacement * angle_cosine_16bit(angle) + x;
    output->y = y;
    output->z = displacement * angle_sine_16bit(angle) + z;
}
