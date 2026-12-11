typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct MapCellSpawnBatchManager MapCellSpawnBatchManager;
typedef struct MapCellSpawnBatchMode MapCellSpawnBatchMode;
typedef struct MapCellSpawnBatchTask MapCellSpawnBatchTask;
typedef struct MapCellSpawnBatchRoute MapCellSpawnBatchRoute;
typedef struct MapCellSpawnBatchCount MapCellSpawnBatchCount;

struct MapCellSpawnBatchCount {
    u32 count_00;
};

struct MapCellSpawnBatchManager {
    u8 pad_00[0x24];
    MapCellSpawnBatchMode *mode_24;
};

struct MapCellSpawnBatchMode {
    u8 pad_00[0x4];
    s32 value_04;
    u8 pad_08[0x4];
    s32 value_0C;
    MapCellSpawnBatchCount *count_10;
    u8 pad_14[0x4];
    MapCellSpawnBatchTask *tasks_18;
    u8 pad_1C[0x4];
    s32 next_20;
};

struct MapCellSpawnBatchTask {
    u8 pad_00[0x24];
    MapCellSpawnBatchRoute *route_24;
    u8 pad_28[0x2c0 - 0x28];
};

struct MapCellSpawnBatchRoute {
    u8 pad_000[0x104];
    f32 value_104;
    u8 pad_108[0x4];
    f32 value_10C;
    u8 pad_110[0x5a];
    u8 value_16A;
    u8 value_16B;
    u8 pad_16C[0xf0];
    u32 value_25C;
    void *value_260;
};

extern f64 lbl_80349180;
extern void (*field_route_handler)(void *object);
extern s32 world_cell_object_count;
extern void map_cell_follower_delayed(void *object);
extern void field_route_default_handler(void *object);
extern void route_script_spawn_into(MapCellSpawnBatchTask *task, u32 selector, void *table);
extern void route_motion_record_init(MapCellSpawnBatchRoute *route);

s32 map_cell_spawn_batch(MapCellSpawnBatchManager *manager, u32 selector) {
    u32 index;
    MapCellSpawnBatchMode *mode;
    MapCellSpawnBatchTask *task;
    void *table;
    s32 value_04;
    s32 value_0C;
    void (*callback_0)(void *object);
    void (*callback_1)(void *object);
    f32 first;

    callback_0 = map_cell_follower_delayed;
    callback_1 = field_route_default_handler;
    mode = manager->mode_24;
    index = mode->next_20;
    task = mode->tasks_18 + index;
    mode->next_20 = index + selector;
    while (index < mode->count_10->count_00 && index < mode->next_20) {
        task->route_24 = (MapCellSpawnBatchRoute *)((u8 *)task + 0x40);
        route_motion_record_init(task->route_24);
        table = mode->count_10;
        value_0C = mode->value_0C;
        value_04 = mode->value_04;
        field_route_handler = callback_0;
        route_script_spawn_into(task, index, table);
        first = (f32)value_04;
        field_route_handler = callback_1;
        task->route_24->value_104 = first;
        task->route_24->value_10C = (f32)value_0C;
        task->route_24->value_16A = (u8)mode->value_04;
        task->route_24->value_16B = (u8)mode->value_0C;
        task->route_24->value_25C = (u32)mode->count_10;
        task->route_24->value_260 = &mode->pad_1C;
        world_cell_object_count++;
        index++;
        task++;
    }

    if (index >= mode->count_10->count_00) {
        goto finish;
    }
    goto incomplete;

finish:
    return 1;
incomplete:
    return 0;
}
