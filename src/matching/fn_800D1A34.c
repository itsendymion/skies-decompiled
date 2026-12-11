typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct PlayerShipScriptedStepRoute {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    s32 field_044;
    s32 field_048;
    s32 field_04C;
    u8 pad_050[0x10];
    f32 field_060;
    u8 pad_064[0x08];
    u32 field_06C;
    u8 pad_070[0x94];
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    u8 pad_110[0x54];
    f32 field_164;
} PlayerShipScriptedStepRoute;

typedef struct PlayerShipScriptedStepTask {
    u8 pad_00[0x24];
    PlayerShipScriptedStepRoute *route_24;
} PlayerShipScriptedStepTask;

typedef struct PlayerShipScriptedStepTransform {
    u8 pad_00[0x54];
    f32 field_054;
    f32 field_058;
    f32 field_05C;
    u32 field_060;
    u32 field_064;
    u32 field_068;
} PlayerShipScriptedStepTransform;

__declspec(section ".sdata2") extern const f32 lbl_80349310;
__declspec(section ".sdata2") extern const f32 lbl_80349334;
extern f32 ship_push_velocity[3];
extern s32 player_script_held;
extern s32 player_control_locked;
extern s32 ship_push_fed;
extern PlayerShipScriptedStepTransform field_persistent_state;

extern void altitude_panel_set_target(f32 value);
extern void camera_angle_panel_set_first_target(u32 value);
extern void camera_angle_panel_set_second_target(u32 value);
extern void camera_angle_panel_set_second_channel(u32 first, u32 second);
extern s32 script_actor_step(PlayerShipScriptedStepRoute *route);
extern void player_apply_route_command(PlayerShipScriptedStepRoute *route);
extern void field_ship_motion_step_sway(PlayerShipScriptedStepRoute *route);

void player_ship_scripted_step(PlayerShipScriptedStepTask *task) {
    s32 previous;
    PlayerShipScriptedStepRoute *route = task->route_24;

    altitude_panel_set_target(route->field_03C);
    camera_angle_panel_set_first_target(route->field_06C);
    camera_angle_panel_set_second_target(route->field_048);

    player_script_held = 1;
    player_control_locked = 1;

    if (script_actor_step(route) == 0) {
        previous = route->field_048;
        player_apply_route_command(route);
        if (previous != route->field_048) {
            camera_angle_panel_set_second_channel(route->field_048, route->field_048);
        }
        field_ship_motion_step_sway(route);

        field_persistent_state.field_054 = route->field_038;
        field_persistent_state.field_058 = route->field_03C;
        field_persistent_state.field_05C = route->field_040;
        field_persistent_state.field_060 = route->field_044;
        field_persistent_state.field_064 = route->field_048;
        field_persistent_state.field_068 = route->field_04C;
    }

    route->field_104 = route->field_038;
    route->field_108 = route->field_03C;
    route->field_10C = route->field_040;
    route->field_060 = lbl_80349310;
    route->field_164 = lbl_80349310;

    if (ship_push_fed == 0) {
        ship_push_velocity[0] *= lbl_80349334;
        ship_push_velocity[1] *= lbl_80349334;
        ship_push_velocity[2] *= lbl_80349334;
    }
    ship_push_fed = 0;
}
