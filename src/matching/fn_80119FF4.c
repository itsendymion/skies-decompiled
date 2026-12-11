typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ObjPlayerActTaskRoute ObjPlayerActTaskRoute;
typedef struct ObjPlayerActTaskTask ObjPlayerActTaskTask;
typedef struct ObjPlayerActTaskGroup ObjPlayerActTaskGroup;
typedef struct ObjPlayerActTaskList ObjPlayerActTaskList;
struct ObjPlayerActTaskList {
    s32 count_00;
    void *entries_04[1];
};

struct ObjPlayerActTaskGroup {
    u8 pad_00[0x14];
    ObjPlayerActTaskList *list_14;
};

struct ObjPlayerActTaskRoute {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u32 field_044;
    u32 field_048;
    u32 field_04C;
    u8 pad_050[0xB0];
    void *resource_100;
    u8 pad_104[0xB4];
    void *resource_1B8;
    void *resource_1BC;
    void *resource_1C0;
    void *resource_1C4;
    ObjPlayerActTaskGroup *group_1C8;
};

struct ObjPlayerActTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    ObjPlayerActTaskRoute *route_24;
};

typedef struct ObjPlayerActTaskRouteState {
    s32 id_00;
    u8 pad_04[4];
    s8 letter_08;
} ObjPlayerActTaskRouteState;

typedef struct ObjPlayerActTaskTransform {
    u8 pad_00[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u32 field_044;
    u32 field_048;
    u32 field_04C;
} ObjPlayerActTaskTransform;

extern s32 field_after_battle;
extern s32 player_script_held;
extern s32 player_control_locked;
extern s32 encounter_gate;
extern u32 player_change_request;
extern u32 player_change_saved_model;
extern ObjPlayerActTaskTask *player_task;
extern ObjPlayerActTaskRoute *player_actor;
extern ObjPlayerActTaskRouteState party_route;
extern ObjPlayerActTaskTransform field_persistent_state;

extern void field_camera_task_create(void);
extern void camera_task_request_shutdown(void);
extern void camera_player_hook_stub(s32 value);
extern s32 script_actor_step(ObjPlayerActTaskRoute *route);
extern void idle_dimmer_reset_counter(void);
extern void camera_look_mode_leave(void);
extern void player_change_execute(s32 value);
extern void player_act_update(ObjPlayerActTaskTask *task);
extern void player_route_object_setup(ObjPlayerActTaskRoute *route);
extern void actor_script_state_create(ObjPlayerActTaskTask *task);
extern void script_handler_install(ObjPlayerActTaskRoute *route, s32 slot, void (*callback)(void));
extern void player_change_take_motion(void);
extern void actor_script_state_free(ObjPlayerActTaskRoute *route);
extern void route_task_release(ObjPlayerActTaskTask *task);
extern void texture_cache_register_list(void *model);
extern void texture_cache_release_list(void *model, s32 mode);
extern void collision_list_unlink(void *resource);
extern void arena_free_list0(void *resource);
extern void arena_free_list0_clone(void *resource);

void obj_player_act_task(ObjPlayerActTaskTask *task) {
    ObjPlayerActTaskList *list;
    void *entry;
    void *model;
    s32 id;
    s32 i;

    player_task = task;
    player_actor = task->route_24;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        field_camera_task_create();
        texture_cache_register_list(task->route_24->resource_100);
        for (i = 1; i < 8; i++) {
            list = task->route_24->group_1C8->list_14;
            entry = list->entries_04[i];
            if (entry != 0) {
                model = (u8 *)entry + 8;
                if (model != 0) {
                    texture_cache_register_list(model);
                }
            }
        }
        player_route_object_setup(task->route_24);
        actor_script_state_create(task);
        script_handler_install(task->route_24, 0x0D, player_change_take_motion);
        task->state_19 = 2;
        break;
    case 1:
    case 2:
        id = party_route.id_00;
        if (id == 0x83 && party_route.letter_08 == 0x65) {
            if (field_after_battle != 0) {
                break;
            }
        }
        if (id == 0) {
            camera_player_hook_stub(0);
        }
        player_script_held = 1;
        player_control_locked = 1;

        if (script_actor_step(task->route_24) != 0) {
            idle_dimmer_reset_counter();
            camera_look_mode_leave();
            encounter_gate = -1;
            break;
        }

        if (encounter_gate != -1) {
            player_script_held = 0;
            player_control_locked = 0;
        }

        player_change_execute(player_change_request);
        player_act_update(task);

        field_persistent_state.field_038 = task->route_24->field_038;
        field_persistent_state.field_03C = task->route_24->field_03C;
        field_persistent_state.field_040 = task->route_24->field_040;
        field_persistent_state.field_044 = task->route_24->field_044;
        field_persistent_state.field_048 = task->route_24->field_048;
        field_persistent_state.field_04C = task->route_24->field_04C;

        if (encounter_gate == -1) {
            encounter_gate = 0;
        }
        break;
    case 0xFF:
        if (player_change_saved_model != 0) {
            player_change_request = 0x7FFFFFFF;
            player_change_execute(0x7FFFFFFF);
        }
        actor_script_state_free(task->route_24);
        texture_cache_release_list(task->route_24->resource_100, 0);
        for (i = 1; i < 9; i++) {
            list = task->route_24->group_1C8->list_14;
            entry = list->entries_04[i];
            model = (u8 *)entry + 8;
            if (model != 0) {
                texture_cache_release_list(model, 0);
            }
        }
        collision_list_unlink(task->route_24->resource_1C0);
        arena_free_list0(task->route_24->resource_1C0);
        task->route_24->resource_1C0 = 0;
        arena_free_list0(task->route_24->resource_1B8);
        arena_free_list0_clone(task->route_24->resource_1C4);
        if (task->route_24->resource_100 != 0) {
            texture_cache_release_list(task->route_24->resource_100, 0);
        }
        camera_task_request_shutdown();
        route_task_release(task);
        player_actor = 0;
        break;
    }
}
