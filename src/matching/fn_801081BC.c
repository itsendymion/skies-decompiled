typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteGroup RouteGroup;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject* route_24;
};

struct RouteGroup {
    u8 pad_00[0x4];
    u32 entry_04;
};

struct RouteObject {
    u8 pad_000[0xE4];
    void* field_E4;
    u8 pad_0E8[0x92];
    u16 field_17A;
    u8 pad_17C[0x4C];
    RouteGroup* group_1C8;
    u8 pad_1CC[0x30];
    s16 mode_1FC;
    s16 field_1FE;
    s16 field_200;
    u8 pad_202[0x3A];
    s32 index_23C;
};

extern void motion_sequence_start(RouteTask* task);
extern s32 motion_sequence_poll_sync(RouteTask* task);
extern void fade_layer_object_shown(RouteObject* route);
extern void texcoord_translate_tree(void* field, s32 first, s32 second, s32 mode);
extern void route_object_draw_with_textures(RouteObject* route);
extern s32 route_motion_sequence_step(RouteObject* route);
extern const char motion_sequence_message[];
extern void debug_print_compiled_out(const char* text, ...);
extern void* stage_block_find_or_allocate(u32 entry_id, u32 size);
extern void route_task_release_models(RouteTask* task);

void motion_sequence_task(RouteTask* task) {
    RouteObject* route;
    s32 state;

    state = task->state_19;
    route = task->route_24;
    switch (state) {
    case 0:
    case 0xFE:
        motion_sequence_start(task);
        break;
    case 1:
        fade_layer_object_shown(route);
        if (motion_sequence_poll_sync(task) != 0) {
            if (task->state_19 == 4) {
                break;
            }
        } else {
            if (route->mode_1FC >= 0) {
                texcoord_translate_tree(route->field_E4, route->field_1FE,
                            route->field_200, route->mode_1FC);
            }
            route_object_draw_with_textures(route);
            break;
        }
    case 2:
        if (route->mode_1FC >= 0) {
            texcoord_translate_tree(route->field_E4, route->field_1FE,
                        route->field_200, route->mode_1FC);
        }
        route_object_draw_with_textures(route);
        if (route_motion_sequence_step(route) == 0) {
            task->state_19 = 1;
        }
        break;
    case 3:
        fade_layer_object_shown(route);
        if (motion_sequence_poll_sync(task) != 0 && task->state_19 == 4) {
            break;
        }
        if (route->mode_1FC >= 0) {
            texcoord_translate_tree(route->field_E4, route->field_1FE,
                        route->field_200, route->mode_1FC);
        }
        route_object_draw_with_textures(route);
        if (route_motion_sequence_step(route) == 0) {
            task->state_19 = 1;
        }
        break;
    case 4:
        motion_sequence_poll_sync(task);
        break;
    case 5:
        debug_print_compiled_out(motion_sequence_message, route->field_17A);
        break;
    default:
        {
            void* record;

            record = stage_block_find_or_allocate((u16)route->group_1C8->entry_04, 4);
            if (record != 0) {
                *(s32*)record = route->index_23C;
            }
            route_task_release_models(task);
        }
        break;
    }
}
