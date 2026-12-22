typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MapCellLoaderTaskResource {
    s32 count_00;
} MapCellLoaderTaskResource;

typedef struct MapCellLoaderTaskPayload {
    u8 previous_00;
    u8 pad_01[3];
    s32 x_04;
    s32 y_08;
    s32 z_0C;
    MapCellLoaderTaskResource *resource_10;
    void *handle_14;
    void *tasks_18;
    s32 stopping_1C;
    s32 word_20;
} MapCellLoaderTaskPayload;

typedef struct MapCellLoaderTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    MapCellLoaderTaskPayload *payload_24;
} MapCellLoaderTaskTask;

typedef struct MapCellLoaderTaskPosition {
    s32 x_00;
    s32 y_04;
    s32 z_08;
} MapCellLoaderTaskPosition;

/* The map-cell loader's private tables (6 rows x 7 columns), held together
 * in one section base by retail (translation-unit-local objects): the loaded
 * resource per cell, the cell's file name and the per-cell status character. */
static MapCellLoaderTaskResource *world_cell_file_requests[6][7];
static char world_cell_file_names[6][7][0x10];
static u8 world_cell_load_status[6][7];
extern u8 *player_actor;
extern s32 player_ship_placed;
extern s32 world_cell_preload_active;
extern s32 world_cell_object_count;
extern char *field_directory;
__declspec(section ".sdata2") extern const char map_cell_loader_format[];

extern s8 map_cell_offset_classify(void *position, MapCellLoaderTaskPosition *state);
extern void *arena_allocate_counted_flagged_list0(s32 value, u32 size);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern MapCellLoaderTaskResource *model_load_with_textures(char *name);
extern s32 map_cell_spawn_batch(MapCellLoaderTaskTask *task, u32 selector);
extern void field_data_register_mode1(s32 first, void *second, void *third);
extern s32 model_load_background_flag(void);
extern void *model_load_start_background(MapCellLoaderTaskTask *task, char *name);
extern s32 model_load_background_status(void *handle);
extern MapCellLoaderTaskResource *model_load_take_background(void *handle);
extern s32 map_cell_run_objects(MapCellLoaderTaskPayload *payload, s32 expire);
extern void field_data_drop_node(void *resource);
extern void arena_free_list0_clone(void *resource);
extern void texture_cache_release_archive(void *resource, s32 flag);
extern void model_load_cancel_background(void *handle);
extern void field_data_drop_node_twin(void *resource);

/* Matching-only emission-order aids: the retail unit lays the resource table
 * and the name table out before the status bytes because earlier functions of
 * the unit touch them first; the selector drops these helpers' text. */
MapCellLoaderTaskResource *(*fn_800C81F0_resources(void))[7]
{
    return world_cell_file_requests;
}

char (*fn_800C81F0_names(void))[7][0x10]
{
    return world_cell_file_names;
}

void map_cell_loader_task(MapCellLoaderTaskTask *task)
{
    MapCellLoaderTaskPayload *payload;
    s8 result;
    u8 flag;
    MapCellLoaderTaskPosition position;
    char name[0x4C];

    if (player_actor == 0) {
        return;
    }
    payload = task->payload_24;
    if (player_ship_placed == 0) {
        world_cell_load_status[task->payload_24->z_0C][task->payload_24->x_04] = 1;
        return;
    }
    position.x_00 = task->payload_24->x_04;
    position.y_04 = task->payload_24->y_08;
    position.z_08 = task->payload_24->z_0C;
    result = map_cell_offset_classify(player_actor + 0x38, &position);

    switch (task->state_19) {
    case 0:
    case 0xFE:
        flag = '1';
        if (world_cell_preload_active == 1) {
            if (world_cell_file_requests[payload->z_0C][payload->x_04] != 0) {
                payload->resource_10 = world_cell_file_requests[payload->z_0C][payload->x_04];
                payload->word_20 = 0;
                payload->tasks_18 = arena_allocate_counted_flagged_list0(payload->resource_10->count_00, 0x2C0);
                payload->stopping_1C = 0;
                task->state_19 = 1;
            } else {
                payload->stopping_1C = 1;
                payload->previous_00 = task->state_19;
                task->state_19 = 2;
                break;
            }
        } else {
            if (result != 'N') {
                fn_8025CB24(name, map_cell_loader_format, field_directory,
                            world_cell_file_names[payload->z_0C][payload->x_04]);
                payload->resource_10 = model_load_with_textures(name);
                payload->word_20 = 0;
                payload->tasks_18 = arena_allocate_counted_flagged_list0(payload->resource_10->count_00, 0x2C0);
                payload->stopping_1C = 0;
                task->state_19 = 1;
            } else {
                payload->stopping_1C = 1;
                payload->previous_00 = task->state_19;
                task->state_19 = 2;
                break;
            }
        }
    case 1:
        flag = '1';
        if (map_cell_spawn_batch(task, 0x1000) == 1) {
            field_data_register_mode1(0x7FFF, payload->resource_10,
                        world_cell_file_names[payload->z_0C][payload->x_04]);
            payload->previous_00 = task->state_19;
            task->state_19 = 6;
        }
        break;
    case 2:
        flag = '0';
        if (result == 'N') {
            break;
        }
        payload->previous_00 = task->state_19;
        task->state_19 = 3;
    case 3:
        flag = '1';
        if (model_load_background_flag() != 0) {
            break;
        }
        fn_8025CB24(name, map_cell_loader_format, field_directory,
                    world_cell_file_names[payload->z_0C][payload->x_04]);
        payload->handle_14 = model_load_start_background(task, name);
        payload->resource_10 = 0;
        payload->previous_00 = task->state_19;
        task->state_19 = 4;
    case 4:
        flag = '1';
        if (model_load_background_status(payload->handle_14) == 1) {
            payload->resource_10 = model_load_take_background(payload->handle_14);
            payload->handle_14 = 0;
            payload->stopping_1C = 0;
            payload->word_20 = 0;
            payload->tasks_18 = arena_allocate_counted_flagged_list0(payload->resource_10->count_00, 0x2C0);
            payload->previous_00 = task->state_19;
            task->state_19 = 5;
        }
        break;
    case 5:
        flag = '1';
        if (model_load_background_flag() != 0) {
            break;
        }
        if (map_cell_spawn_batch(task, 1) == 1) {
            field_data_register_mode1(0x7FFF, payload->resource_10,
                        world_cell_file_names[payload->z_0C][payload->x_04]);
            payload->previous_00 = task->state_19;
            task->state_19 = 6;
        }
        break;
    case 6:
        flag = '0';
        if (result == 'N') {
            payload->stopping_1C = 1;
            payload->previous_00 = task->state_19;
            task->state_19 = 7;
            while (map_cell_run_objects(payload, 0) != 0) {
            }
        } else {
            map_cell_run_objects(payload, 1);
        }
        break;
    case 7:
        flag = '1';
        if (payload->resource_10 != 0) {
            field_data_drop_node(payload->resource_10);
        }
        world_cell_object_count -= payload->resource_10->count_00;
        arena_free_list0_clone(payload->tasks_18);
        payload->tasks_18 = 0;
        texture_cache_release_archive(payload->resource_10, 0);
        arena_free_list0_clone(payload->resource_10);
        payload->resource_10 = 0;
        payload->previous_00 = task->state_19;
        task->state_19 = 2;
        break;
    case 0xFF:
        flag = '1';
        if (payload->handle_14 != 0) {
            model_load_cancel_background(payload->handle_14);
        }
        if (payload->resource_10 != 0) {
            field_data_drop_node_twin(payload->resource_10);
        }
        if (payload->tasks_18 != 0) {
            payload->stopping_1C = 1;
            map_cell_run_objects(payload, 0);
            arena_free_list0_clone(payload->tasks_18);
        }
        if (payload->resource_10 != 0) {
            texture_cache_release_archive(payload->resource_10, 0);
            arena_free_list0_clone(payload->resource_10);
        }
        task->flags_18 |= 0x40;
        break;
    }
    world_cell_load_status[task->payload_24->z_0C][task->payload_24->x_04] = flag;
}
