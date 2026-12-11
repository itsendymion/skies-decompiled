typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RisingParticleStartSpec {
    u8 pad_00[0x30];
    u32 scale_30;
    u32 rate_34;
    u32 fall_38;
} RisingParticleStartSpec;

typedef struct RisingParticleStartResource {
    u8 pad_00[4];
    u32 count_04;
} RisingParticleStartResource;

typedef struct RisingParticleStartController {
    u8 pad_00[0x10];
    RisingParticleStartSpec *spec_10;
    u8 pad_14[0x0C];
    RisingParticleStartResource *resource_20;
    u8 pad_24[0x38];
    f32 direction_5C;
    f32 direction_60;
    f32 direction_64;
} RisingParticleStartController;

typedef struct RisingParticleStartRoute {
    u8 pad_00[0x1C];
    f32 rate_1C;
    u8 pad_20[0x18];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[0x18];
    f32 delta_5C[3];
    u8 pad_68[0x0C];
    s16 state_74;
    u8 pad_76[0x8A];
    RisingParticleStartResource *resource_100;
    u8 pad_104[0x18];
    f32 offset_11C;
    f32 offset_120;
    f32 offset_124;
    u8 pad_128[0x46];
    s16 flag_16E;
    u8 pad_170[0x58];
    RisingParticleStartController *controller_1C8;
    u8 pad_1CC[0x50];
    u8 index_21C;
    u8 count_21D;
    u8 phase_21E;
    u8 pad_21F[0x31];
    f32 fall_250;
} RisingParticleStartRoute;

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B38;
extern const f32 lbl_80349B70;
extern const f32 lbl_80349B80;
extern const f32 lbl_80349B84;
extern const f32 lbl_80349B88;
extern const f32 lbl_80349B8C;
extern const f32 lbl_80349B90;
extern const f32 lbl_80349B94;

extern s32 route_record100_active(RisingParticleStartRoute *route);
extern s32 route_controller_record20_active(RisingParticleStartRoute *route);
extern void texture_cache_register_list(void *resource);
extern void object_param_block_set_defaults(s32 value, RisingParticleStartRoute *route);
extern s32 route_parameter_count_at_least(RisingParticleStartRoute *route, s32 id);
extern s32 route_has_controller(RisingParticleStartRoute *route);
extern void rising_particle_axis_velocity(RisingParticleStartRoute *route, f32 *output);
extern s32 game_rand(void);

static inline void fn_80104D64_start(RisingParticleStartRoute *route)
{
    f32 value;
    f32 clamped;
    f32 scale;

    if (route == 0) {
        return;
    }
    route->flag_16E = 3;
    object_param_block_set_defaults(0, route);
    value = lbl_80349B34;
    if (route_parameter_count_at_least(route, 0xE) != 0) {
        value = lbl_80349B80 + (f32)route->controller_1C8->spec_10->rate_34 / lbl_80349B38;
        clamped = value > lbl_80349B34 ? lbl_80349B34 : value;
        value = clamped < -1.0f ? -1.0f : clamped;
    }
    route->rate_1C = value;
    value = lbl_80349B80;
    if (route_parameter_count_at_least(route, 0xE) != 0) {
        value = -(f32)route->controller_1C8->spec_10->fall_38 / lbl_80349B38;
        value = value > lbl_80349B84 ? lbl_80349B84 : value;
    }
    route->fall_250 = value;
    if (&route->offset_11C != 0 && route_has_controller(route) != 0 && route_parameter_count_at_least(route, 0xE) != 0) {
        scale = (f32)route->controller_1C8->spec_10->scale_30 / lbl_80349B38;
        route->offset_11C = scale * route->controller_1C8->direction_5C;
        route->offset_120 = scale * route->controller_1C8->direction_60;
        route->offset_124 = scale * route->controller_1C8->direction_64;
    }
    rising_particle_axis_velocity(route, route->delta_5C);
    route->state_74 = 5;
}

void rising_particle_start(RisingParticleStartRoute *route)
{
    u32 count;
    u32 span;

    if (route == 0) {
        return;
    }
    route->count_21D = 0;
    route->phase_21E = 0;
    if (route_record100_active(route) != 0) {
        route->count_21D = route->resource_100->count_04;
    }
    if (route_controller_record20_active(route) != 0) {
        route->resource_100 = route->controller_1C8->resource_20;
        count = route->count_21D;
        if (count != 0) {
            span = route->controller_1C8->resource_20->count_04 / count;
            route->phase_21E = count * (route->index_21C % span);
        }
    }
    if (route_record100_active(route) != 0) {
        texture_cache_register_list(route->resource_100);
    }
    fn_80104D64_start(route);
    route->y_3C += lbl_80349B88 * (lbl_80349B70 * (f32)game_rand()) - lbl_80349B8C;
    route->x_38 += lbl_80349B90 * (f32)(route->index_21C & 1) - lbl_80349B94;
    route->z_40 += lbl_80349B90 * (f32)(route->index_21C & 1) - lbl_80349B94;
}
