typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct NpcWalkerTaskSettings {
    s32 count_00;
    s32 kind_04;
    u8 pad_08[8];
    s32 value_10;
} NpcWalkerTaskSettings;

typedef struct NpcWalkerTaskContainer {
    u8 pad_00[0x10];
    NpcWalkerTaskSettings *settings_10;
} NpcWalkerTaskContainer;

typedef struct NpcWalkerTaskResource {
    u8 pad_00[4];
    void *handle_04;
} NpcWalkerTaskResource;

typedef struct NpcWalkerTaskRoute {
    u8 pad_000[4];
    s32 field_004;
    u8 pad_008[0x6C];
    s16 field_074;
    u8 pad_076[0x8A];
    NpcWalkerTaskResource *resource_100;
    u8 pad_104[0x6C];
    u16 level_170;
    s16 field_172;
    u8 pad_174[2];
    u16 flags_176;
    u8 pad_178[0x18];
    f32 speed_190;
    u8 pad_194[0x14];
    f32 field_1A8;
    u8 pad_1AC[0x0C];
    void *handle_1B8;
    u8 pad_1BC[0x0C];
    NpcWalkerTaskContainer *container_1C8;
    u8 pad_1CC[0x50];
    u8 level_21C;
} NpcWalkerTaskRoute;

typedef struct NpcWalkerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    NpcWalkerTaskRoute *route_24;
} NpcWalkerTaskTask;

extern s32 object_draw_cull_off;
extern const f32 lbl_80349A68;

extern s32 route_parameter_count_at_least(NpcWalkerTaskRoute *route, s32 kind);
extern void *ground_probe_state_new(s32 first, s32 second, s32 kind);
extern void *texture_cache_register_list(void *handle);
extern void object_param_block_set_defaults(s32 type, NpcWalkerTaskRoute *route);
extern void actor_record_motion_restart(NpcWalkerTaskRoute *route, u32 index);
extern f32 route_table_value_fraction_twin(NpcWalkerTaskRoute *route, s32 id);
extern s32 controller_table_nonempty(NpcWalkerTaskRoute *route);
extern s32 route_pick_next_state(NpcWalkerTaskRoute *route);
extern void actor_script_state_create(NpcWalkerTaskTask *task);
extern void script_handler_install(NpcWalkerTaskRoute *route, s32 slot, void (*callback)(void));
extern void npc_walker_script_handler(void);
extern void field_npc_route_driver(NpcWalkerTaskTask *task);
extern void follower_place_beside_ship(NpcWalkerTaskRoute *route);
extern void route_object_draw_plain_wrapped(NpcWalkerTaskRoute *route);
extern void actor_script_state_free(NpcWalkerTaskRoute *route);
extern void texture_cache_release_list(NpcWalkerTaskResource *resource, s32 mode);
extern void arena_free_list0(void *handle);
extern void route_task_release(NpcWalkerTaskTask *task);

static inline void set_level(NpcWalkerTaskRoute *route, u8 level) {
    if (route != 0) {
        route->level_21C = level;
    }
}

static inline u8 get_level(NpcWalkerTaskRoute *route) {
    u8 level = 1;
    if (route != 0) {
        level = route->level_21C;
    }
    return level;
}

static inline void apply_level(NpcWalkerTaskRoute *route, u8 level) {
    if (route != 0) {
        route->level_170 = level;
        actor_record_motion_restart(route, route->level_170);
    }
}

void npc_walker_task(NpcWalkerTaskTask *task) {
    NpcWalkerTaskRoute *route;
    s32 saved = object_draw_cull_off;
    s32 kind;
    void *handle;
    s32 ready;
    NpcWalkerTaskSettings *settings;
    s32 value;
    NpcWalkerTaskResource *resource;

    object_draw_cull_off = 1;
    route = task->route_24;
    switch (task->state_19) {
    case 0:
        kind = 0;
        if (route_parameter_count_at_least(route, 0xE) != 0) {
            kind = route->container_1C8->settings_10->kind_04;
        }
        handle = ground_probe_state_new(0xFFFF, kind & 0xFFFF, 2);
        route->handle_1B8 = handle;
        if (handle == 0) {
            return;
        }
        if (route->resource_100 != 0 && route->resource_100->handle_04 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        task->state_19 = 1;
    case 1:
        object_param_block_set_defaults(0, route);
        route->field_074 = 5;
        route->field_004 = 0;
        set_level(route, 10);
        apply_level(route, get_level(route));
        route->speed_190 = route_table_value_fraction_twin(route, 0xC);
        route->field_1A8 = lbl_80349A68;
        route->field_172 = 0;
        ready = route != 0 && controller_table_nonempty(route) != 0 && route_parameter_count_at_least(route, 0xE) != 0;
        if (ready == 0) {
            task->state_19 = 10;
        } else {
            task->state_19 = route_pick_next_state(route);
            actor_script_state_create(task);
            script_handler_install(route, 0xD, npc_walker_script_handler);
            field_npc_route_driver(task);
        }
        settings = route->container_1C8->settings_10;
        if (settings->count_00 > 3) {
            value = settings->value_10;
        } else {
            value = 0;
        }
        if (value >= 0) {
            route->flags_176 |= 0x1000;
        }
        break;
    default:
        field_npc_route_driver(task);
        break;
    case 0xA:
        if (route != 0) {
            controller_table_nonempty(route);
            route_parameter_count_at_least(route, 0xE);
            if (route != 0) {
                follower_place_beside_ship(route);
                route_object_draw_plain_wrapped(route);
            }
        }
        break;
    case 0xB:
    case 0xFF:
        actor_script_state_free(route);
        resource = route->resource_100;
        if (resource != 0 && resource->handle_04 != 0) {
            texture_cache_release_list(resource, 0);
        }
        arena_free_list0(route->handle_1B8);
        route->handle_1B8 = 0;
        route_task_release(task);
        break;
    case 0xFE:
        break;
    }
    object_draw_cull_off = saved;
}
