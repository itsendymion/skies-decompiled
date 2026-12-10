typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct RouteRecord {
    f32 input_x;
    f32 input_y;
    f32 values[9];
} RouteRecord;

typedef struct RouteTable {
    u32 header;
    RouteRecord records[7];
} RouteTable;

typedef struct RouteData {
    u8 pad_00[0x10];
    RouteTable *records_10;
} RouteData;

typedef struct RouteObject {
    u8 pad_00[0x1C8];
    RouteData *data_1C8;
} RouteObject;

typedef struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteObject *route_24;
} RouteTask;

typedef struct RouteGlobals {
    u8 pad_00[0x38];
    f32 input_x_38;
    f32 input_y_3C;
    f32 input_z_40;
} RouteGlobals;

extern RouteGlobals *player_actor;
extern s32 player_ship_placed;

extern void bytes_clear(void *destination, u32 size);
extern f32 world_wrapped_distance_falloff(s32 x, s32 y, f32 input_x, f32 input_y);
extern void route_task_release(RouteTask *task);
extern void scene_light_set_colour(s32 selector, f32 x, f32 y, f32 z);
extern void scene_light_set_directional(s32 selector, f32 x, f32 y, f32 z,
                        f32 rx, f32 ry, f32 rz);

void fld_lightch_task(RouteTask *task) {
    RouteRecord *record;
    RouteData *data;
    RouteObject *route;
    RouteGlobals *globals = player_actor;
    RouteRecord work;
    f32 total;
    f32 weight;
    f32 input_x;
    f32 input_y;
    s32 i;
    s32 j;

    route = task->route_24;
    data = route->data_1C8;
    record = data->records_10->records;

    if (globals == 0) {
        return;
    }

    if (task->state_19 != 0xFF && player_ship_placed == 0) {
        return;
    }

    switch (task->state_19) {
    case 1:
        break;
    case 0:
        total = 0.0f;
        input_x = globals->input_x_38;
        input_y = globals->input_z_40;
        bytes_clear(&work, sizeof(work));

        for (i = 0; i < 7; i++) {
            weight = world_wrapped_distance_falloff((s32)record->input_x, (s32)record->input_y,
                                 input_x, input_y);
            total += weight;
            for (j = 0; j < 9; j++)
                work.values[j] += weight * record->values[j];
            record++;
        }

        for (j = 0; j < 9; j++)
            work.values[j] /= total;

        scene_light_set_colour(0x7FFFFFFF, work.values[0], work.values[1],
                    work.values[2]);
        scene_light_set_directional(0x7FFFFFFF, work.values[6], work.values[7],
                     work.values[8], work.values[3], work.values[4],
                     work.values[5]);

        break;
    case 0xFF:
        route_task_release(task);
        break;
    default:
        break;
    }
}
