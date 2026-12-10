typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800D1E58Route {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u32 field_044;
    u32 field_048;
    u8 pad_04C[0xB8];
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    u8 pad_110[0x66];
    u16 field_176;
    u8 pad_178[0x4C];
    void *field_1C4;
    u8 pad_1C8[0x80];
    void *field_248;
} Fn800D1E58Route;

typedef struct Fn800D1E58Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 field_20;
    Fn800D1E58Route *route_24;
} Fn800D1E58Task;

typedef struct Fn800D1E58Flags {
    u8 pad_00[0x88];
    u32 flags_88;
} Fn800D1E58Flags;

extern Fn800D1E58Task *player_task;
extern Fn800D1E58Route *player_actor;
extern s32 player_script_held;
extern s32 player_control_locked;
extern s32 player_ship_placed;
extern const f32 lbl_803493C0;
extern const f32 lbl_803493B4;
extern Fn800D1E58Flags event_flag_bits;

extern void field_ship_actor_setup(Fn800D1E58Task *task);
extern void field_ship_route_update(Fn800D1E58Task *task);
extern void player_ship_scripted_step(Fn800D1E58Task *task);
extern void actor_entry_table_release(Fn800D1E58Route *route);
extern s32 script_actor_step(Fn800D1E58Route *route);
extern void player_apply_route_command(Fn800D1E58Route *route);
extern void altitude_panel_set_done(s32 value);
extern void altitude_panel_set_step_kind(s32 value);
extern void camera_angle_panel_set_done(s32 value);
extern void camera_angle_panel_set_step_kind(s32 value);
extern void altitude_panel_snap_spring(f32 first, f32 second);
extern void camera_angle_panel_set_first_channel(s32 first, s32 second);
extern void camera_angle_panel_set_second_channel(u32 first, u32 second);
extern void sound_request_stop_by_id(void *resource);
extern void actor_script_state_free(Fn800D1E58Route *route);
extern void sailing_panels_close_all(void);
extern void camera_task_request_shutdown(void);
extern void arena_free_list0_clone(void *resource);
extern void route_task_release(Fn800D1E58Task *task);

void player_ship_task(Fn800D1E58Task *task) {
    Fn800D1E58Route *route = task->route_24;

    player_task = task;
    player_actor = route;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        field_ship_actor_setup(task);
        player_script_held = 1;
        player_control_locked = 1;
        task->state_19 = 1;
        task->field_20 = lbl_803493C0;
        break;
    case 1:
        player_script_held = 1;
        player_control_locked = 1;
        if (script_actor_step(route) == 0) {
            player_apply_route_command(route);
        }
        if (lbl_803493B4 == route->field_038 ||
            lbl_803493B4 == route->field_03C ||
            lbl_803493B4 == route->field_040) {
            break;
        }
        player_ship_placed = 1;
        route->field_104 = route->field_038;
        route->field_108 = route->field_03C;
        route->field_10C = route->field_040;
        if ((event_flag_bits.flags_88 & 0x20000) == 0) {
            altitude_panel_set_done(0);
            altitude_panel_set_step_kind(0);
            camera_angle_panel_set_done(0);
            camera_angle_panel_set_step_kind(2);
        }
        altitude_panel_snap_spring(route->field_03C, route->field_03C);
        camera_angle_panel_set_first_channel(0, 0);
        camera_angle_panel_set_second_channel(route->field_048, route->field_048);
        task->state_19 = 2;
        break;
    case 2:
        if ((event_flag_bits.flags_88 & 0x10000) != 0) {
            task->state_19 = 3;
        }
        player_ship_scripted_step(task);
        route->field_176 |= 0x1000;
        break;
    case 3:
        field_ship_route_update(task);
        break;
    case 0xFF:
        route = task->route_24;
        if (route->field_248 != 0) {
            sound_request_stop_by_id(route->field_248);
            route->field_248 = 0;
        }
        actor_script_state_free(task->route_24);
        sailing_panels_close_all();
        camera_task_request_shutdown();
        arena_free_list0_clone(route->field_1C4);
        actor_entry_table_release(route);
        route_task_release(task);
        break;
    }
}
