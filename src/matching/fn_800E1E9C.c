typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MapCellsMarkVisitedTypeData {
    s32 count;
    u32 params[16];
} MapCellsMarkVisitedTypeData;

typedef struct MapCellsMarkVisitedContainer {
    u8 pad_00[0x10];
    MapCellsMarkVisitedTypeData *type_data;
} MapCellsMarkVisitedContainer;

typedef struct MapCellsMarkVisitedState {
    u8 pad_00[0x1C8];
    MapCellsMarkVisitedContainer *container;
} MapCellsMarkVisitedState;

typedef struct MapCellsMarkVisitedGlobal {
    u8 pad_00[0x38];
    f32 x;
    f32 y;
    f32 z;
} MapCellsMarkVisitedGlobal;

typedef struct MapCellsMarkVisitedVector {
    f32 x;
    f32 y;
    f32 z;
} MapCellsMarkVisitedVector;

extern MapCellsMarkVisitedGlobal *player_actor;
extern u32 event_flag_bits[];

extern void minimap_point_from_world(s32 mode, MapCellsMarkVisitedState *state, f32 *out_x, f32 *out_y, f32 x,
                        f32 y, f32 z);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(void *matrix, const void *source, void *destination);
extern void map_texture_copy_visited(MapCellsMarkVisitedState *state);

/* Parameter n (1-based) of the state's type data, or 0 when the list is shorter. */
#define STATE_PARAM(state, n)                                                   \
    ((state)->container->type_data->count > (n) - 1                            \
         ? (state)->container->type_data->params[(n) - 1]                      \
         : 0)

/* Sets the flag bit of the 16x16 map cell that contains world position (x, z). */
static inline void fn_800E1E9C_mark_cell(MapCellsMarkVisitedState *state, f32 x, f32 z)
{
    s32 cell_x = (s32)x / 8;
    s32 cell_z = (s32)z / 8;

    if (cell_x < 0) {
        cell_x = 0;
    } else if (cell_x > 15) {
        cell_x = 15;
    }
    if (cell_z < 0) {
        cell_z = 0;
    } else if (cell_z > 15) {
        cell_z = 15;
    }

    event_flag_bits[(cell_x + STATE_PARAM(state, 16) + cell_z * 16) >> 5] |=
        1u << ((cell_x + STATE_PARAM(state, 16) + cell_z * 16) & 31);
}

s32 map_cells_mark_visited(MapCellsMarkVisitedState *state)
{
    MapCellsMarkVisitedVector transformed;
    MapCellsMarkVisitedVector position;
    f32 matrix[4][4];
    f32 x_offset;
    f32 z_offset;
    f32 x;
    f32 z;
    u32 rotation;

    minimap_point_from_world(STATE_PARAM(state, 14), state, &position.x, &position.z, player_actor->x,
                player_actor->y, player_actor->z);

    x_offset = 64.0f + (f32)STATE_PARAM(state, 11);
    z_offset = 64.0f + (f32)STATE_PARAM(state, 12);
    position.x -= x_offset;
    position.y = 0.0f;
    position.z -= z_offset;

    rotation = STATE_PARAM(state, 15);
    render_matrix_set_identity(matrix);
    render_matrix_rotate_zyx(matrix, 0, (s32)(182.04445f * (f32)rotation), 0);
    render_matrix_transform_direction(matrix, &position, &transformed);

    x = transformed.x + x_offset;
    z = transformed.z + z_offset;
    x -= (f32)STATE_PARAM(state, 11);
    z -= (f32)STATE_PARAM(state, 12);

    fn_800E1E9C_mark_cell(state, 1.0f + x, 1.0f + z);
    fn_800E1E9C_mark_cell(state, 1.0f + x, z - 5.0f);
    fn_800E1E9C_mark_cell(state, x - 5.0f, 1.0f + z);
    fn_800E1E9C_mark_cell(state, x - 5.0f, z - 5.0f);

    map_texture_copy_visited(state);
    return 1;
}
