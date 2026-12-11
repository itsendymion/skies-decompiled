typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldShipSpawnWakeObjectInner {
    char pad_00[0x24];
    u16 flags_24;
} FieldShipSpawnWakeObjectInner;

typedef struct FieldShipSpawnWakeObjectTable {
    char pad_00[0x14];
    void **entries_14;
    char pad_18[0x1C - 0x18];
    void **entries_1C;
} FieldShipSpawnWakeObjectTable;

typedef struct FieldShipSpawnWakeDataTable {
    char pad_00[0x20];
    s32 count_20;
} FieldShipSpawnWakeDataTable;

typedef struct FieldShipSpawnWakeObject {
    char pad_000[0x38];
    f32 x_038;
    f32 y_03c;
    f32 z_040;
    u32 rot_044;
    u32 rot_048;
    u32 rot_04c;
    char pad_050[0x170 - 0x50];
    u16 state_170;
    char pad_172[0x18C - 0x172];
    f32 field_18c;
    f32 field_190;
    char pad_194[0x19C - 0x194];
    s32 field_19c;
    char pad_1A0[0x1B8 - 0x1A0];
    FieldShipSpawnWakeObjectInner *field_1b8;
    char pad_1BC[0x1C8 - 0x1BC];
    FieldShipSpawnWakeObjectTable *field_1c8;
} FieldShipSpawnWakeObject;

typedef struct FieldShipSpawnWakeRouteObject {
    char pad_000[0x38];
    f32 x_038;
    f32 y_03c;
    f32 z_040;
    u32 rot_044;
    u32 rot_048;
    u32 rot_04c;
    char pad_050[0xB4 - 0x50];
    f32 field_0b4;
    f32 field_0b8;
    f32 field_0bc;
    char pad_0C0[0xE4 - 0xC0];
    void *field_0e4;
    void *field_0e8;
    char pad_0EC[0x100 - 0xEC];
    void *field_100;
    char pad_104[0x16C - 0x104];
    u16 field_16c;
    char pad_16E[0x190 - 0x16E];
    f32 field_190;
    char pad_194[0x24C - 0x194];
    f32 field_24c;
    f32 field_250;
    f32 field_254;
    f32 field_258;
} FieldShipSpawnWakeRouteObject;

typedef struct FieldShipSpawnWakeRouteTask {
    char pad_00[0x24];
    FieldShipSpawnWakeRouteObject *route_24;
} FieldShipSpawnWakeRouteTask;

extern f32 player_step_effects[];
extern f32 lbl_80349E20;
extern f32 lbl_80349E94;
extern void *player_task;

extern s32 player_variant_index(void);
extern void fading_model_task(void);
extern FieldShipSpawnWakeRouteTask *route_actor_task_spawn(void *allocator, void *kind);

s32 field_ship_spawn_wake(FieldShipSpawnWakeObject *arg0) {
    FieldShipSpawnWakeObject *obj;
    u16 index;
    u16 state;
    f32 *table;
    f32 *field_b4;
    f32 *field_b8;
    f32 *field_bc;
    f32 *threshold_ptr;
    f32 *row_ptr;
    FieldShipSpawnWakeDataTable *base;
    s32 outer;
    s32 inner;

    obj = arg0;
    index = (obj->field_1b8->flags_24 >> 4) & 0xF;
    if (index != 1) {
        return index;
    }

    if (player_variant_index() != 0) {
        return index;
    }

    state = obj->state_170;
    if (state == 2) {
        base = (FieldShipSpawnWakeDataTable *)player_step_effects;
    } else if ((state == 4) || (state == 3)) {
        base = (FieldShipSpawnWakeDataTable *)&player_step_effects[0x1B];
    } else {
        return index;
    }

    threshold_ptr = (f32 *)base;
    row_ptr = (f32 *)base;
    for (outer = 0; outer < 2; threshold_ptr++, row_ptr += 3, outer++) {
        f32 threshold = *threshold_ptr;
        f32 current = obj->field_18c;

        if ((threshold <= current) && ((obj->field_190 + threshold) > current) && (obj->field_19c == 1)) {
            f32 active;

            active = lbl_80349E94;
            table = (f32 *)base;
            field_b4 = row_ptr + 2;
            field_b8 = row_ptr + 3;
            field_bc = row_ptr + 4;
            inner = 0;
            while (inner < base->count_20) {
                FieldShipSpawnWakeRouteTask *task;
                FieldShipSpawnWakeRouteObject *route;
                f32 float_value;

                task = route_actor_task_spawn(player_task, fading_model_task);
                task->route_24->field_0e4 = *(void **)obj->field_1c8->entries_14[((s32 *)table)[9] + 1];
                task->route_24->field_100 = (char *)obj->field_1c8->entries_14[((s32 *)table)[9] + 1] + 8;
                route = task->route_24;
                route->field_0e8 = obj->field_1c8->entries_1C[((s32 *)table)[12] + 1];
                if (inner == 1) {
                    route = task->route_24;
                    route->field_190 = lbl_80349E20;
                }
                route = task->route_24;
                route->field_190 = active;
                float_value = obj->x_038;
                route = task->route_24;
                route->x_038 = float_value;
                float_value = obj->y_03c;
                route = task->route_24;
                route->y_03c = float_value;
                float_value = obj->z_040;
                route = task->route_24;
                route->z_040 = float_value;
                task->route_24->rot_044 = obj->rot_044;
                task->route_24->rot_048 = obj->rot_048;
                task->route_24->rot_04c = obj->rot_04c;
                float_value = *field_b4;
                route = task->route_24;
                route->field_0b4 = float_value;
                float_value = *field_b8;
                route = task->route_24;
                route->field_0b8 = float_value;
                float_value = *field_bc;
                route = task->route_24;
                route->field_0bc = float_value;
                route = task->route_24;
                route->field_16c = 1;
                float_value = table[15];
                route = task->route_24;
                route->field_24c = float_value;
                float_value = table[18];
                route = task->route_24;
                route->field_250 = float_value;
                float_value = table[21];
                route = task->route_24;
                route->field_254 = float_value;
                float_value = table[24];
                table++;
                route = task->route_24;
                route->field_258 = float_value;
                inner++;
            }
        }
    }

    return index;
}
