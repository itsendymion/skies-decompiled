typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipSelectorFollowerTaskObject {
    u8 pad_000[0x04];
    u8 kind_04;
    u8 pad_005[0x12F];
    s32 rank_134;
    u8 pad_138[0x04];
    void *buffer_13C;
} ShipSelectorFollowerTaskObject;

typedef struct ShipSelectorFollowerTaskSlot {
    ShipSelectorFollowerTaskObject *object_00;
    u8 *transform_04;
} ShipSelectorFollowerTaskSlot;

typedef struct ShipSelectorFollowerTaskLeader {
    u8 pad_00[0x24];
    struct ShipSelectorFollowerTaskRoute *route_24;
} ShipSelectorFollowerTaskLeader;

typedef struct ShipSelectorFollowerTaskParams {
    s32 count_00;
    s32 values_04[15];
} ShipSelectorFollowerTaskParams;

typedef struct ShipSelectorFollowerTaskSource {
    u8 pad_00[0x10];
    ShipSelectorFollowerTaskParams *params_10;
} ShipSelectorFollowerTaskSource;

typedef struct ShipSelectorFollowerTaskRoute {
    u8 pad_000[0x100];
    void *model_100;
    u8 pad_104[0x76];
    u16 id_17A;
    u8 pad_17C[0x4C];
    ShipSelectorFollowerTaskSource *source_1C8;
    u8 pad_1CC[0x1C];
    ShipSelectorFollowerTaskLeader *leader_1E8;
    u8 pad_1EC[0x50];
    ShipSelectorFollowerTaskSlot *slot_23C;
    ShipSelectorFollowerTaskSlot *anchor_240;
} ShipSelectorFollowerTaskRoute;

typedef struct ShipSelectorFollowerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    ShipSelectorFollowerTaskRoute *route_24;
} ShipSelectorFollowerTaskTask;

extern void *memset(void *destination, int value, u32 size);
extern ShipSelectorFollowerTaskSlot *ship_selector_create_work_slot(ShipSelectorFollowerTaskRoute *route);
extern void *arena_allocate_tracked(u32 size);
extern ShipSelectorFollowerTaskLeader *field_record_spawned_object(u32 key);
extern void debug_print_compiled_out(const char *format, ...);
extern s32 script_actor_step(ShipSelectorFollowerTaskRoute *route);
extern void ship_selector_draw_actor(ShipSelectorFollowerTaskRoute *route, ShipSelectorFollowerTaskSlot *slot);
extern void ship_context_build_matrix(void *destination, ShipSelectorFollowerTaskRoute *route, void *position_offset,
                        void *rotation_offset, void *callback);
extern void ship_selector_update(ShipSelectorFollowerTaskRoute *route, ShipSelectorFollowerTaskSlot *slot);
extern void matrix_transform_copy_to_object(ShipSelectorFollowerTaskRoute *route, void *destination, u8 kind);
extern void arena_free_list0_clone(void *resource);
extern void ship_selector_resources_free(ShipSelectorFollowerTaskSlot *slot);
extern void actor_script_state_free(ShipSelectorFollowerTaskRoute *route);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(ShipSelectorFollowerTaskTask *task);
extern void texture_cache_register_list(void *resource);
extern void actor_script_state_create(ShipSelectorFollowerTaskTask *task);

void ship_selector_follower_task(ShipSelectorFollowerTaskTask *task) {
    ShipSelectorFollowerTaskRoute *route = task->route_24;
    ShipSelectorFollowerTaskSlot *slot;
    ShipSelectorFollowerTaskObject *object;
    ShipSelectorFollowerTaskParams *params;
    ShipSelectorFollowerTaskLeader *leader;
    void *buffer;
    u8 *anchor_transform;
    u8 *destination;
    ShipSelectorFollowerTaskObject *created;
    s32 rank;
    u32 key;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        texture_cache_register_list(route->model_100);
        actor_script_state_create(task);
        task->state_19 = 1;
        break;
    case 1:
        slot = ship_selector_create_work_slot(route);
        route->slot_23C = slot;
        created = slot->object_00;
        buffer = arena_allocate_tracked(0x40);
        memset(buffer, 0, 0x40);
        created->buffer_13C = buffer;
        params = route->source_1C8->params_10;
        if (params->count_00 > 13) {
            rank = params->values_04[13];
        } else {
            rank = 0;
        }
        created->rank_134 = rank;
        params = route->source_1C8->params_10;
        if (params->count_00 > 14) {
            key = params->values_04[14];
        } else {
            key = 0;
        }
        leader = field_record_spawned_object(key);
        route->leader_1E8 = leader;
        if (leader == 0) {
            debug_print_compiled_out("Leader Ship Is Nothing %d", route->id_17A);
        }
        route->anchor_240 = route->leader_1E8->route_24->slot_23C;
        task->state_19 = 2;
        /* fall through */
    case 2:
        if (script_actor_step(task->route_24) == 0) {
            slot = route->slot_23C;
            object = slot->object_00;
            destination = slot->transform_04 + 0x80;
            buffer = object->buffer_13C;
            anchor_transform = route->anchor_240->transform_04;
            ship_selector_draw_actor(route, slot);
            ship_context_build_matrix(anchor_transform + 0x40, route, 0, 0, buffer);
            ship_selector_update(route, slot);
            matrix_transform_copy_to_object(route, destination, object->kind_04);
        }
        break;
    case 0xFF:
        slot = route->slot_23C;
        object = slot->object_00;
        if (object != 0 && object->buffer_13C != 0) {
            arena_free_list0_clone(object->buffer_13C);
            object->buffer_13C = 0;
        }
        ship_selector_resources_free(slot);
        route->slot_23C = 0;
        actor_script_state_free(task->route_24);
        if (route->model_100 != 0) {
            texture_cache_release_list(route->model_100, 0);
        }
        route_task_release(task);
        break;
    }
}
