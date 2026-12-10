typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteLink80104B70 RouteLink80104B70;
typedef struct RouteSource80104B70 RouteSource80104B70;
typedef struct RouteObject80104B70 RouteObject80104B70;

struct RouteLink80104B70 {
    u8 pad_00[0x1C];
    f32 value_1C;
};

struct RouteSource80104B70 {
    u8 pad_00[0x24];
    RouteLink80104B70 *link_24;
};

struct RouteObject80104B70 {
    u8 pad_00[0x1C];
    f32 value_1C;
    u8 pad_20[0x18];
    f32 value_38;
    f32 value_3C;
    f32 value_40;
    u8 pad_44[0x0C];
    f32 value_50;
    f32 value_54;
    f32 value_58;
    f32 delta_5C;
    f32 delta_60;
    f32 delta_64;
    u8 pad_68[0xB4];
    f32 delta_11C;
    f32 delta_120;
    f32 delta_124;
    u8 pad_128[0xA0];
    void *controller_1C8;
    u8 pad_1CC[0x51];
    u8 state_21D;
    u8 state_21E;
    u8 pad_21F[0x31];
    f32 delta_250;
};

extern f32 fade_value_add_clamped(f32 value, f32 delta);
extern s32 fade_layer_object_shown(RouteObject80104B70 *route);
extern void route_object_draw_animated_model(RouteObject80104B70 *route, int arg1, int arg2);

void rising_particle_move_draw(RouteObject80104B70 *route, RouteSource80104B70 *source) {
    f32 saved;

    if (route != 0) {
        route->value_38 += route->delta_5C;
        route->value_3C += route->delta_60;
        route->value_40 += route->delta_64;
        route->value_50 += route->delta_11C;
        route->value_54 += route->delta_120;
        route->value_58 += route->delta_124;
        route->value_1C = fade_value_add_clamped(route->value_1C, route->delta_250);
        fade_layer_object_shown(route);

        if (source != 0 && source->link_24 != 0) {
            saved = route->value_1C;
            route->value_1C += source->link_24->value_1C;
            route_object_draw_animated_model(route, route->state_21E, route->state_21D);
            route->value_1C = saved;
        } else {
            route_object_draw_animated_model(route, route->state_21E, route->state_21D);
        }
    }
}
