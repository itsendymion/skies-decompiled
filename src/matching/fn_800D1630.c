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

typedef struct FieldShipRouteUpdateRoute {
    u8 pad_000[0x38];
    Vec3 position_038;
    s32 field_044;
    s32 field_048;
    s32 field_04C;
    u8 pad_050[0x10];
    f32 field_060;
    u8 pad_064[0xA0];
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    u8 pad_110[0x54];
    f32 field_164;
} FieldShipRouteUpdateRoute;

typedef struct FieldShipRouteUpdateTask {
    u8 pad_00[0x24];
    FieldShipRouteUpdateRoute *route_24;
} FieldShipRouteUpdateTask;

typedef struct FieldShipRouteUpdateTransform {
    u8 pad_00[0x54];
    f32 field_054;
    f32 field_058;
    f32 field_05C;
    u32 field_060;
    u32 field_064;
    u32 field_068;
} FieldShipRouteUpdateTransform;

typedef struct FieldShipRouteUpdateController {
    u8 pad_00[8];
    u32 flags_08;
} FieldShipRouteUpdateController;

typedef struct FieldShipRouteUpdateMenuState {
    s32 field_00;
    s32 field_04;
    u8 pad_08[0xC];
} FieldShipRouteUpdateMenuState;

__declspec(section ".sdata2") extern const f32 lbl_80349310;
__declspec(section ".sdata2") extern const f32 lbl_8034931C;
__declspec(section ".sdata2") extern const f32 lbl_80349334;
__declspec(section ".sdata2") extern const f32 lbl_803493A4;
__declspec(section ".sdata2") extern const f32 lbl_803493A8;
__declspec(section ".sdata2") extern const f32 lbl_803493AC;
__declspec(section ".sdata2") extern const f32 lbl_803493B0;

extern f32 ship_push_velocity[3];
extern f32 ship_collision_offset[3];
extern s32 ship_push_fed;
extern s32 player_script_held;
extern s32 player_control_locked;
extern s32 player_input_diverted;
extern s32 active_pad_index;
extern FieldShipRouteUpdateTransform field_persistent_state;
extern FieldShipRouteUpdateController *pad_record_table[];
extern FieldShipRouteUpdateMenuState party_route;

extern void altitude_panel_set_target(f32 value);
extern void camera_angle_panel_set_first_target(u32 value);
extern void camera_angle_panel_set_second_target(u32 value);
extern void camera_angle_panel_set_second_channel(u32 first, u32 second);
extern s32 script_actor_step(FieldShipRouteUpdateRoute *route);
extern void player_apply_route_command(FieldShipRouteUpdateRoute *route);
extern void field_ship_motion_step_sway(FieldShipRouteUpdateRoute *route);
extern s32 field_mode11_not_two(void);
extern s32 encounter_scene_task_start(s32 value);
extern void world_map_reveal_cells_under_ship(Vec3 *position);
extern void field_ship_steering_step(FieldShipRouteUpdateRoute *route);
extern void field_ship_push_axes(Vec3 *position, FieldShipRouteUpdateRoute *route);
extern void field_ship_settle_position(FieldShipRouteUpdateRoute *route, Vec3 *current,
                        Vec3 *target);
extern void field_ship_push_out_volumes(FieldShipRouteUpdateRoute *route);
extern s32 field_ship_may_hold(FieldShipRouteUpdateRoute *route);
extern void *player_ground_against_collision(FieldShipRouteUpdateRoute *route);
extern s32 player_scan_touch_volumes(FieldShipRouteUpdateRoute *route);

void field_ship_route_update(FieldShipRouteUpdateTask *task) {
    s32 mode;
    Vec3 target;
    Vec3 initial;
    s32 previous;
    FieldShipRouteUpdateRoute *route = task->route_24;

    altitude_panel_set_target(route->position_038.y);
    camera_angle_panel_set_first_target(*(u32 *)((u8 *)route + 0x6C));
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

        target.x = route->position_038.x;
        target.y = route->position_038.y;
        target.z = route->position_038.z;

        if (player_input_diverted != 1) {
            FieldShipRouteUpdateController *controller =
                pad_record_table[active_pad_index];
            u32 flags = controller->flags_08;

            /* Retail leaves mode unassigned when flag 0x800 is set and
               field_mode11_not_two reports zero. */
            if ((flags & 0x00000800) != 0) {
                if (field_mode11_not_two() != 0) {
                    mode = encounter_scene_task_start(1);
                }
            } else if ((flags & 0x00001000) != 0) {
                mode = encounter_scene_task_start(0);
            } else {
                mode = 0;
            }

            if (mode == 0) {
                player_script_held = 0;
                player_control_locked = 0;
            }

            world_map_reveal_cells_under_ship(&route->position_038);
            field_ship_steering_step(route);
            initial.x = route->position_038.x;
            initial.y = route->position_038.y;
            initial.z = route->position_038.z;
            field_ship_push_axes(&route->position_038, route);
            field_ship_settle_position(route, &route->position_038, &target);
            field_ship_push_out_volumes(route);

            if (field_ship_may_hold(route) != 0) {
                ship_collision_offset[0] *= lbl_8034931C;
                ship_collision_offset[1] *= lbl_8034931C;
                ship_collision_offset[2] *= lbl_8034931C;

                if (initial.x == route->position_038.x &&
                    initial.y == route->position_038.y &&
                    initial.z == route->position_038.z) {
                    /* Keep the collision-adjusted position unchanged. */
                } else {
                    ship_collision_offset[0] += route->position_038.x - initial.x;
                    ship_collision_offset[1] += route->position_038.y - initial.y;
                    ship_collision_offset[2] += route->position_038.z - initial.z;
                }
            } else {
                route->position_038.x = target.x;
                route->position_038.y = target.y;
                route->position_038.z = target.z;
            }

            player_ground_against_collision(route);
            if (mode == 0) {
                player_scan_touch_volumes(route);
            }
        } else {
            route->field_060 = lbl_80349310;
            route->field_164 = lbl_80349310;
        }

        if (party_route.field_04 == 0x63) {
            f32 difference;
            f32 x;
            f32 z;

            x = route->position_038.x;
            difference = x - lbl_803493A4;
            if (difference < lbl_80349310) {
                route->position_038.x = lbl_803493A8 + difference;
                target.x = lbl_803493A8 + target.x - lbl_803493A4;
            } else {
                difference = x - lbl_803493A8;
                if (difference > lbl_80349310) {
                    route->position_038.x = lbl_803493A4 + difference;
                    target.x = lbl_803493A4 + target.x - lbl_803493A8;
                }
            }

            z = route->position_038.z;
            difference = z - lbl_803493AC;
            if (difference < lbl_80349310) {
                route->position_038.z = lbl_803493B0 + difference;
                target.z = lbl_803493B0 + target.z - lbl_803493AC;
            } else {
                difference = z - lbl_803493B0;
                if (difference > lbl_80349310) {
                    route->position_038.z = lbl_803493AC + difference;
                    target.z = lbl_803493AC + target.z - lbl_803493B0;
                }
            }
        }

        field_persistent_state.field_054 = route->position_038.x;
        field_persistent_state.field_058 = route->position_038.y;
        field_persistent_state.field_05C = route->position_038.z;
        field_persistent_state.field_060 = route->field_044;
        field_persistent_state.field_064 = route->field_048;
        field_persistent_state.field_068 = route->field_04C;
        route->field_104 = target.x;
        route->field_108 = target.y;
        route->field_10C = target.z;
    } else {
        route->field_104 = route->position_038.x;
        route->field_108 = route->position_038.y;
        route->field_10C = route->position_038.z;
        route->field_060 = lbl_80349310;
        route->field_164 = lbl_80349310;
    }

    if (ship_push_fed == 0) {
        ship_push_velocity[0] *= lbl_80349334;
        ship_push_velocity[1] *= lbl_80349334;
        ship_push_velocity[2] *= lbl_80349334;
    }
    ship_push_fed = 0;
}

