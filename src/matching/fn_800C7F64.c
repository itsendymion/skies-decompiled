typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

/* Grid step state passed to map_cell_offset_classify (same layout as map_cell_loader_task's). */
typedef struct WorldCellFilesRequestStep {
    s32 x_00;
    s32 y_04;
    s32 z_08;
} WorldCellFilesRequestStep;

/* Name-variant rule: a two-character key compared at name + 4, and the
 * index of the byte in script_byte_variables that selects the variant letter. */
typedef struct WorldCellFilesRequestRule {
    const char *key_00;
    s32 flag_04;
} WorldCellFilesRequestRule;

extern s32 world_base_files_pending;
extern void *world_base_file_data[2];
extern s32 world_cell_files_loaded;
extern s32 world_cell_preload_active;
extern s32 player_footprint_points;
extern s32 party_route[];
extern s32 field_after_battle;
extern s32 saved_pose_valid[2];
extern s32 world_map_warp_pending;
extern char *field_directory;
extern u8 saved_pose_coords[];
extern u8 world_map_warp_position[];
__declspec(section ".sdata2") extern const char map_cell_loader_format[];
extern const char world_cell_path_suffix[];
extern const char map_cell_grid_format[];
extern void *world_cell_file_requests[6][7];
extern char world_cell_file_names[6][7][0x10];
extern WorldCellFilesRequestRule world_cell_variant_rules[];
extern u8 script_byte_variables[];

extern int fn_8025CB24(char *destination, const char *format, ...);
extern void *field_data_request(char *path, s32 priority);
extern int fn_8025EF48(const char *left, const char *right, u32 count);
extern s8 map_cell_offset_classify(void *position, WorldCellFilesRequestStep *state);
extern void board_tile_load_callback(void *unused, void *object);
extern void *file_request_queue_read_with_callback(char *path, void (*callback)(void *, void *), s32 value);

/* Rewrites the variant letter (name[6]) from the first rule whose key
 * matches the two characters at name + 4. */
static inline void select_variant(char *name)
{
    s32 rule;
    const char *key;
    WorldCellFilesRequestRule *entry;

    key = name + 4;
    for (rule = 0, entry = world_cell_variant_rules; entry->key_00; entry++, rule++) {
        if (fn_8025EF48(key, entry->key_00, 2) == 0) {
            name[6] = script_byte_variables[world_cell_variant_rules[rule].flag_04] + 'a';
            break;
        }
    }
}

void world_cell_files_request(void)
{
    char first_path[64];
    char tile_path[64];
    WorldCellFilesRequestStep step;
    s32 column;
    s32 row;
    void *origin;

    world_base_files_pending = 0;
    if (player_footprint_points == 1 && party_route[1] == 99) {
        fn_8025CB24(first_path, map_cell_loader_format, field_directory, world_cell_path_suffix);
        world_base_file_data[0] = field_data_request(first_path, 0x7FFF);
        world_base_files_pending++;
    }

    if (player_footprint_points == 1 && party_route[1] == 99 &&
        ((field_after_battle == 1 && saved_pose_valid[1] == 1) || world_map_warp_pending == 1)) {
        world_cell_preload_active = 1;
        world_cell_files_loaded = 0;
        if (field_after_battle == 1 && saved_pose_valid[1] == 1) {
            origin = saved_pose_coords + 12;
        } else {
            origin = world_map_warp_position;
        }
        for (row = 0; row < 6; row++) {
            for (column = 0; column < 7; column++) {
                char *name = world_cell_file_names[row][column];

                fn_8025CB24(name, map_cell_grid_format, 5 - row, column);
                select_variant(name);
                step.x_00 = column;
                step.y_04 = 0;
                step.z_08 = row;
                if (map_cell_offset_classify(origin, &step) != 'N') {
                    fn_8025CB24(tile_path, map_cell_loader_format, field_directory, name);
                    world_cell_file_requests[row][column] = file_request_queue_read_with_callback(tile_path, board_tile_load_callback, 0);
                } else {
                    world_cell_file_requests[row][column] = 0;
                }
            }
        }
    } else {
        world_cell_preload_active = 0;
    }
}
