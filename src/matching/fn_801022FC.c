typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct FallingObjectSetupSpec {
    u8 pad_00[0x24];
    s32 offset_24[3];
    u8 pad_30[0x0C];
    s32 heading_3C;
} FallingObjectSetupSpec;

typedef struct FallingObjectSetupNode {
    u8 pad_00[0x10];
    FallingObjectSetupSpec *spec_10;
    u8 pad_14[0x30];
    f32 position_44[3];
} FallingObjectSetupNode;

typedef struct FallingObjectSetupRoute {
    u8 pad_000[0x38];
    f32 position_38[3];
    u8 pad_044[0x24];
    s32 angle_68;
    s32 field_6C;
    s32 field_70;
    s16 state_74;
    u8 pad_076[0x8E];
    f32 offset_104[3];
    u8 pad_110[0x70];
    s32 field_180;
    u8 pad_184[0x38];
    void *resource_1BC;
    u8 pad_1C0[0x08];
    FallingObjectSetupNode *node_1C8;
    u8 pad_1CC[0x20];
    u8 flag_1EC;
    u8 pad_1ED[0x63];
    f32 scale_250;
    f32 value_254;
    f32 value_258;
} FallingObjectSetupRoute;

extern const f32 lbl_80349B30;

extern void object_param_block_set_defaults(s32 value, FallingObjectSetupRoute *route);
extern s32 route_has_controller(FallingObjectSetupRoute *route);
extern s32 route_parameter_count_at_least(FallingObjectSetupRoute *route, s32 id);
extern f32 route_table_value_fraction(FallingObjectSetupRoute *route, s32 id);
extern void collision_list_update_world(void *resource);

static inline s32 fn_801022FC_heading(FallingObjectSetupRoute *route)
{
    s32 angle = 0;

    route->angle_68 = angle;
    route->field_6C = angle;
    route->field_70 = angle;
    if (route_parameter_count_at_least(route, 0xF) != 0) {
        angle = (s32)(lbl_80349B30 * (f32)route->node_1C8->spec_10->heading_3C);
    }
    return angle;
}

void falling_object_setup(FallingObjectSetupRoute *route)
{
    f32 value;

    if (route == 0) {
        return;
    }
    object_param_block_set_defaults(0, route);
    route->state_74 = 5;
    if (route_has_controller(route) != 0) {
        route->position_38[0] = route->node_1C8->position_44[0];
        route->position_38[1] = route->node_1C8->position_44[1];
        route->position_38[2] = route->node_1C8->position_44[2];
    }
    value = 0.0f;
    if (route != 0) {
        value = 12.5f;
    }
    route->scale_250 = value;
    route->angle_68 = fn_801022FC_heading(route);
    value = 0.0f;
    if (route_parameter_count_at_least(route, 0xF) != 0) {
        value = route_table_value_fraction(route, 0xC);
    }
    route->value_254 = value;
    value = 0.0f;
    if (route_parameter_count_at_least(route, 0xF) != 0) {
        value = route_table_value_fraction(route, 0xD);
    }
    route->value_258 = value;
    route->flag_1EC = 0;
    route->field_180 = 0;
    if (&route->offset_104 != 0) {
        route->offset_104[0] = 0.0f;
        route->offset_104[1] = 0.0f;
        route->offset_104[2] = 0.0f;
        if (route_parameter_count_at_least(route, 0xF) != 0) {
            route->offset_104[0] = (f32)route->node_1C8->spec_10->offset_24[0];
            route->offset_104[1] = (f32)route->node_1C8->spec_10->offset_24[1];
            route->offset_104[2] = (f32)route->node_1C8->spec_10->offset_24[2];
        }
    }
    collision_list_update_world(route->resource_1BC);
}
