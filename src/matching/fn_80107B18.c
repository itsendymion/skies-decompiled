typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject* route_24;
};

struct RouteObject {
    u8 pad_00[0x74];
    u16 state_74;
    u8 pad_76[0x8A];
    void* resource_100;
    u8 pad_104[0x6A];
    u16 motion_state_16E;
};

extern s32 route_record100_active(RouteObject* route);
extern void texture_cache_register_list(void* resource);
extern void object_param_block_set_defaults(s32 type, RouteObject* route);
extern void actor_script_state_create(RouteTask* task);
extern void ship_route_select_pointer(RouteObject* route, s32 id);
extern s32 script_actor_step(RouteObject* route);
extern void fade_layer_object_shown(RouteObject* route);
extern void route_object_draw_with_textures(RouteObject* route);
extern void actor_script_state_free(RouteObject* route);
extern void texture_cache_release_list(void* resource, s32 value);
extern void route_task_release(RouteTask* task);

void onepic_task(RouteTask* task) {
    RouteObject* route;
    s32 state;

    route = task->route_24;
    state = task->state_19;
    if (state == 3) {
        goto state_3;
    }
    if (state >= 3) {
        goto high_state;
    }
    if (state == 1) {
        goto state_1;
    }
    if (state >= 1) {
        goto done;
    }
    if (state >= 0) {
        goto state_0;
    }
    goto done;

high_state:
    if (state == 0xFF) {
        goto state_3;
    }
    if (state >= 0xFF) {
        goto done;
    }
    return;

state_0:
        if (route_record100_active(route) != 0) {
            texture_cache_register_list(route->resource_100);
        }
        route->motion_state_16E = 3;
        object_param_block_set_defaults(0, route);
        route->state_74 = 5;
        actor_script_state_create(task);
        ship_route_select_pointer(route, 2);
        task->state_19 = 1;
state_1:
        if (script_actor_step(route) == 0) {
            fade_layer_object_shown(route);
            route_object_draw_with_textures(route);
        }
    goto done;

state_3:
        actor_script_state_free(route);
        if (route_record100_active(route) != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);

done:
    ;
}
