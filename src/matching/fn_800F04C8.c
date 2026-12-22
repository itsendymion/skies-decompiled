#pragma fp_contract on

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MarkerTable21 {
    s16 values[21];
} MarkerTable21;

typedef struct MarkerSlot {
    u8 index[4];
} MarkerSlot;

typedef struct CameraState {
    u8 pad_000[0x74];
    MarkerSlot slots[12][14];
    u8 pad_314[0xAE4];
    void *resource_table;
} CameraState;

typedef struct CameraManagerLevel1 {
    u8 pad_00[0x20];
    void *resource;
} CameraManagerLevel1;

typedef struct CameraManager {
    u8 pad_00[4];
    CameraManagerLevel1 *level1;
} CameraManager;

typedef struct MarkerObject {
    u8 pad_00[8];
    u32 height;
    u8 pad_0C[8];
    f32 x;
    f32 y;
} MarkerObject;

typedef struct RenderContext {
    u32 words[10];
} RenderContext;

extern const MarkerTable21 worldmap_marker_sprite_indices;
extern const f32 lbl_803499EC;
extern const f32 lbl_8034998C;
extern CameraManager *worldmap_screen_model;
extern CameraState *worldmap_screen_state;

extern void draw_context_init_default(RenderContext *context);
extern s32 draw_context_push(RenderContext *context);
extern int sprite_select_loaded_texture_list(void *resource, int mode);
extern MarkerObject *sprite_file_find_group(void *table, u32 index);
extern void sprite_group_draw_marker(MarkerObject *object, f32 depth, f32 scale, f32 alpha);
extern void sprite_rect_empty_forward(void);
extern void draw_context_pop(void *destination);
extern void draw_context_reapply_full(void);

s32 route_camera_marker_grid_draw(void) {
    RenderContext context;
    MarkerTable21 marker_indices = worldmap_marker_sprite_indices;
    s32 last;
    f32 depth = lbl_803499EC;
    int row;
    MarkerObject *marker;

    draw_context_init_default(&context);
    draw_context_push(&context);
    last = sprite_select_loaded_texture_list(worldmap_screen_model->level1->resource, 1);
    if (last != 0) {
        for (row = 0; row < 12; row++) {
            int column;

            for (column = 0; column < 14; column++) {
                if (worldmap_screen_state->slots[row][column].index[0] != 0) {
                    s16 index = marker_indices.values[worldmap_screen_state->slots[row][column].index[0]];
                    marker = sprite_file_find_group(worldmap_screen_state->resource_table, index);
                    marker->x = (f32)(0x24 + (column * 0x20));
                    marker->y = (f32)(0x35 + (row * 0x20));
                    sprite_group_draw_marker(marker, depth, 1.0f, 1.0f);
                    depth += lbl_8034998C * marker->height;
                }
                if (worldmap_screen_state->slots[row][column].index[1] != 0) {
                    s16 index = marker_indices.values[worldmap_screen_state->slots[row][column].index[1]];
                    marker = sprite_file_find_group(worldmap_screen_state->resource_table, index);
                    marker->x = (f32)(0x34 + (column * 0x20));
                    marker->y = (f32)(0x35 + (row * 0x20));
                    sprite_group_draw_marker(marker, depth, 1.0f, 1.0f);
                    depth += lbl_8034998C * marker->height;
                }
                if (worldmap_screen_state->slots[row][column].index[2] != 0) {
                    s16 index = marker_indices.values[worldmap_screen_state->slots[row][column].index[2]];
                    marker = sprite_file_find_group(worldmap_screen_state->resource_table, index);
                    marker->x = (f32)(0x24 + (column * 0x20));
                    marker->y = (f32)(0x45 + (row * 0x20));
                    sprite_group_draw_marker(marker, depth, 1.0f, 1.0f);
                    depth += lbl_8034998C * marker->height;
                }
                if (worldmap_screen_state->slots[row][column].index[3] != 0) {
                    s16 index = marker_indices.values[worldmap_screen_state->slots[row][column].index[3]];
                    marker = sprite_file_find_group(worldmap_screen_state->resource_table, index);
                    marker->x = (f32)(0x34 + (column * 0x20));
                    marker->y = (f32)(0x45 + (row * 0x20));
                    sprite_group_draw_marker(marker, depth, 1.0f, 1.0f);
                    depth += lbl_8034998C * marker->height;
                }
            }
        }
        sprite_rect_empty_forward();
    }
    draw_context_pop(0);
    draw_context_reapply_full();
    return last;
}
