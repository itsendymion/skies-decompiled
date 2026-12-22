typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MapCellGridTaskResource {
    s32 count_00;
} MapCellGridTaskResource;

typedef struct MapCellGridTaskPayload {
    u8 previous_00;
    u8 pad_01[3];
    s32 x_04;
    s32 y_08;
    s32 z_0C;
    u8 pad_10[0x14];
} MapCellGridTaskPayload;

typedef struct MapCellGridTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    MapCellGridTaskPayload *payload_24;
} MapCellGridTaskTask;

typedef struct MapCellGridTaskEntry {
    const char *name_00;
    s32 index_04;
} MapCellGridTaskEntry;

typedef struct MapCellGridTaskRuntime {
    u8 pad_00[0x88];
    u32 flags_88;
} MapCellGridTaskRuntime;

/* The map-cell loader's private tables (6 rows x 7 columns), held together in
 * one section base by retail (translation-unit-local objects). This function
 * builds the file names, spawns the loader tasks and checks the status bytes. */
static MapCellGridTaskResource *world_cell_file_requests[6][7];
static char world_cell_file_names[6][7][0x10];
static char world_cell_load_status[6][7];
static MapCellGridTaskTask *map_cell_tasks[6][7];

extern const char map_cell_grid_format[];
extern const char map_cell_grid_message[];
extern MapCellGridTaskEntry world_cell_variant_rules[];
extern u8 script_byte_variables[];
extern MapCellGridTaskRuntime event_flag_bits;
extern s32 world_cell_object_count;
extern f32 world_cell_fade_range[2];

extern int fn_8025CB24(char *destination, const char *format, ...);
extern int fn_8025EF48(const char *left, const char *right, u32 count);
extern MapCellGridTaskTask *task_create_after_parent(MapCellGridTaskTask *parent, void *callback);
extern void map_cell_loader_task(MapCellGridTaskTask *task);
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_allocate_counted_flagged_list0(s32 value, u32 size);
extern void route_object_fade_set_colour(s32 value);
extern void route_object_fade_set_floats(f32 x, f32 z);
extern void route_object_fade_set_mode(s32 value);
extern void route_object_fade_set_active(s32 value);
extern int task_release(MapCellGridTaskTask *task);
extern void route_task_release(MapCellGridTaskTask *task);

/* Matching-only emission-order aids: the retail unit lays the tables out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops these helpers' text. */
MapCellGridTaskResource *(*fn_800C8998_resources(void))[7]
{
    return world_cell_file_requests;
}

char (*fn_800C8998_names(void))[7][0x10]
{
    return world_cell_file_names;
}

char (*fn_800C8998_status(void))[7]
{
    return world_cell_load_status;
}

void map_cell_grid_task(MapCellGridTaskTask *task)
{
    s32 column;
    s32 row;
    s32 k;
    s32 clear;
    MapCellGridTaskTask *child;

    switch (task->state_19) {
    case 0:
        for (row = 0; row < 6; row++) {
            for (column = 0; column < 7; column++) {
                fn_8025CB24(world_cell_file_names[row][column], map_cell_grid_format, 5 - row, column);
                for (k = 0; world_cell_variant_rules[k].name_00 != 0; k++) {
                    if (fn_8025EF48(world_cell_file_names[row][column] + 4, world_cell_variant_rules[k].name_00, 2) == 0) {
                        world_cell_file_names[row][column][6] = script_byte_variables[world_cell_variant_rules[k].index_04] + 'a';
                        break;
                    }
                }
                child = task_create_after_parent(task, map_cell_loader_task);
                map_cell_tasks[row][column] = child;
                if (child == 0) {
                    debug_print_compiled_out(map_cell_grid_message);
                }
                child->payload_24 = arena_allocate_counted_flagged_list0(1, 0x24);
                child->payload_24->x_04 = column;
                child->payload_24->y_08 = 0;
                child->payload_24->z_0C = row;
            }
        }
        world_cell_object_count = 0;
        world_cell_fade_range[0] = 0.0f;
        world_cell_fade_range[1] = -2000.0f;
        route_object_fade_set_colour(-1);
        route_object_fade_set_floats(world_cell_fade_range[0], world_cell_fade_range[1]);
        route_object_fade_set_mode(1);
        route_object_fade_set_active(1);
        task->state_19 = 2;
        break;
    case 2:
        clear = 1;
        for (row = 0; row < 6; row++) {
            for (column = 0; column < 7; column++) {
                if (world_cell_load_status[row][column] == '1') {
                    clear = 0;
                }
            }
        }
        if (clear == 1) {
            event_flag_bits.flags_88 |= 0x10000;
        }
        break;
    case 0xFE:
        break;
    case 0xFF:
        for (row = 0; row < 6; row++) {
            for (column = 0; column < 7; column++) {
                task_release(map_cell_tasks[row][column]);
            }
        }
        route_task_release(task);
        break;
    }
}
