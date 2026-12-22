typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MapExitRouteTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} MapExitRouteTaskVec3;

typedef struct MapExitRouteTaskData {
    s32 count_00;
    u8 pad_04[0x20];
    s32 id_24;
    s32 value_28;
} MapExitRouteTaskData;

typedef struct MapExitRouteTaskEntry {
    u8 pad_00[4];
    u32 id_04;
    u8 pad_08[8];
    MapExitRouteTaskData *data_10;
    u8 pad_14[0x30];
    MapExitRouteTaskVec3 position_44;
    u8 pad_50[4];
    f32 angle_54;
    u8 pad_58[0x10];
} MapExitRouteTaskEntry;

typedef struct MapExitRouteTaskTable {
    s32 count;
    MapExitRouteTaskEntry *entries;
} MapExitRouteTaskTable;

typedef struct MapExitRouteTaskRoute {
    u8 pad_00[0x1BC];
    void *list_1BC;
    u8 pad_1C0[8];
    MapExitRouteTaskEntry *entry_1C8;
    MapExitRouteTaskTable *table_1CC;
    u8 pad_1D0[0x8C];
    MapExitRouteTaskEntry *exit_25C;
} MapExitRouteTaskRoute;

typedef struct MapExitRouteTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 timer_20;
    MapExitRouteTaskRoute *route_24;
} MapExitRouteTaskTask;

typedef struct MapExitRouteTaskTarget {
    u8 pad_00[0x2A];
    s16 id_2A;
    s16 value_2C;
    s16 value_2E;
} MapExitRouteTaskTarget;

typedef struct MapExitRouteTaskGlobal {
    u8 pad_00[0x38];
    MapExitRouteTaskVec3 position_38;
    u8 pad_44[4];
    u32 angle_48;
    u8 pad_4C[0x16C];
    MapExitRouteTaskTarget *target_1B8;
    void *list_1BC;
} MapExitRouteTaskGlobal;

extern MapExitRouteTaskGlobal *player_actor;
extern char map_exit_route_message[];
extern const f32 lbl_80349BE4;
extern const f32 lbl_80349BFC;

extern void route_task_release(MapExitRouteTaskTask *task);
extern void debug_print_compiled_out(char *format, ...);
extern s32 collision_lists_touch(void *left, void *right);
extern void warp_entry_ids_set(s32 first, s32 second);
extern void matrix_transform_point(MapExitRouteTaskVec3 *destination, const MapExitRouteTaskVec3 *source, s32 angle);
extern void player_ship_route_place(MapExitRouteTaskVec3 *position, u32 *angle);

static inline MapExitRouteTaskEntry *find_entry(MapExitRouteTaskTable *table, u16 key)
{
    MapExitRouteTaskEntry *entry;
    s32 i;

    entry = table->entries;
    for (i = table->count; i != 0; i--, entry++) {
        if ((u16)entry->id_04 == key) {
            return entry;
        }
    }
    return 0;
}

void map_exit_route_task(MapExitRouteTaskTask *task)
{
    MapExitRouteTaskRoute *route;
    MapExitRouteTaskEntry *entry;
    MapExitRouteTaskEntry *exit;
    MapExitRouteTaskData *data;
    MapExitRouteTaskVec3 offset;
    u32 angle;
    s32 base_angle;
    s32 exit_angle;
    s32 first;
    s32 second;
    u16 key;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        route = task->route_24;
        data = route->entry_1C8->data_10;
        key = data->count_00 > 8 ? data->id_24 : 0;
        entry = find_entry(route->table_1CC, key);
        route->exit_25C = entry;
        if (entry == 0) {
            debug_print_compiled_out(map_exit_route_message, key);
        }
        task->state_19 = 1;
        task->timer_20 = lbl_80349BE4;
        break;

    case 1:
        if (player_actor == 0) {
            break;
        }
        if (player_actor->list_1BC == 0) {
            break;
        }
        route = task->route_24;
        if (collision_lists_touch(route->list_1BC, player_actor->list_1BC) == 0) {
            break;
        }
        entry = route->entry_1C8;
        offset.x = player_actor->position_38.x - entry->position_44.x;
        offset.y = player_actor->position_38.y - entry->position_44.y;
        offset.z = player_actor->position_38.z - entry->position_44.z;
        base_angle = (u16)(lbl_80349BFC * entry->angle_54);
        angle = (u16)player_actor->angle_48 - base_angle;
        exit = task->route_24->exit_25C;
        data = exit->data_10;
        first = data->count_00 > 8 ? data->id_24 : 0;
        second = data->count_00 > 9 ? data->value_28 : 0;
        warp_entry_ids_set(first, second);
        if (player_actor->target_1B8 != 0) {
            player_actor->target_1B8->id_2A = first;
            player_actor->target_1B8->value_2E = -1;
            player_actor->target_1B8->value_2C = -1;
        }
        exit_angle = (u16)(s32)(lbl_80349BFC * exit->angle_54);
        matrix_transform_point(&offset, &offset, exit_angle - base_angle);
        offset.x = exit->position_44.x + offset.x;
        offset.y = exit->position_44.y + offset.y;
        offset.z = exit->position_44.z + offset.z;
        angle = exit_angle + angle;
        player_ship_route_place(&offset, &angle);
        break;

    case 0xFF:
        route_task_release(task);
        break;
    }
}
