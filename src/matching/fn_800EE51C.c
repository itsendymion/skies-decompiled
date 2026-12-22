typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct StageRecord {
    u16 map_00;
    u16 pad_02;
    const char *model_path_04;
} StageRecord;

typedef struct CameraState {
    s32 mode_00;
    u8 pad_04[8];
    s32 current_x_0C;
    s32 current_y_10;
    s32 row_14;
    s32 zero_18;
    s32 cell_1C;
    s32 edge_flags_20;
    s32 adjusted_x_24;
    s32 adjusted_y_28;
    s16 status_2C;
    s16 status_2E;
    u8 pad_30[6];
    s16 cell_36;
    s16 stage_38;
    s16 category_3A;
    s32 raw_x_3C;
    s32 raw_y_40;
    StageRecord selected_44;
    f32 route_x_4C[5];
    f32 route_y_60[5];
    u8 pad_74[0x2A0];
    u8 active_314[29];
    u8 pad_331[3];
    Vec2 points_334[29];
    u8 pad_41C[0x60];
    u8 map_47C[0x7E0];
} CameraState;

typedef struct Entity {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
} Entity;

extern CameraState *worldmap_screen_state;
extern void *worldmap_screen_map_file;
extern void *worldmap_screen_slot_model;
extern f32 worldmap_sprite_rotation;
extern const char worldmap_stage_model_path1[];
extern const char worldmap_stage_model_path2[];
extern const char worldmap_stage_model_path3[];
extern const char worldmap_stage_model_path4[];
extern const char worldmap_stage_model_path5[];
extern const char worldmap_stage_model_path6[];
extern const char worldmap_stage_model_path7[];
extern const char worldmap_stage_model_path8[];
extern const char worldmap_stage_model_path9[];
extern const char worldmap_stage_model_path10[];
extern const char worldmap_stage_model_path11[];
extern const char worldmap_stage_model_path12[];
extern const char worldmap_stage_model_path13[];
extern const char worldmap_stage_model_path14[];
extern const char worldmap_stage_model_path15[];
extern const char worldmap_stage_model_path16[];
extern const char worldmap_stage_model_path17[];

StageRecord worldmap_screen_stage_records[17] = {
    { 1, 0, worldmap_stage_model_path1 },
    { 2, 0, worldmap_stage_model_path2 },
    { 2, 0, worldmap_stage_model_path3 },
    { 2, 0, worldmap_stage_model_path4 },
    { 1, 0, worldmap_stage_model_path5 },
    { 1, 0, worldmap_stage_model_path6 },
    { 3, 0, worldmap_stage_model_path7 },
    { 2, 0, worldmap_stage_model_path8 },
    { 3, 0, worldmap_stage_model_path9 },
    { 3, 0, worldmap_stage_model_path10 },
    { 3, 0, worldmap_stage_model_path11 },
    { 3, 0, worldmap_stage_model_path12 },
    { 2, 0, worldmap_stage_model_path13 },
    { 3, 0, worldmap_stage_model_path14 },
    { 3, 0, worldmap_stage_model_path15 },
    { 3, 0, worldmap_stage_model_path16 },
    { 3, 0, worldmap_stage_model_path17 },
};
Vec2 worldmap_screen_hotspot_points[3][29] = {
    {
        { 106.0f, 362.0f },
        { 77.0f, 267.0f },
        { 158.0f, 183.0f },
        { 140.0f, 75.0f },
        { 160.0f, 54.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { 289.0f, 216.0f },
        { 394.0f, 177.0f },
        { 363.0f, 122.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
    },
    {
        { 208.0f, 284.0f },
        { 196.0f, 219.0f },
        { 241.0f, 165.0f },
        { 239.0f, 95.0f },
        { 252.0f, 71.0f },
        { 324.0f, 42.0f },
        { -1.0f, -1.0f },
        { 340.0f, 188.0f },
        { 402.0f, 164.0f },
        { 384.0f, 124.0f },
        { -1.0f, -1.0f },
        { 82.0f, 231.0f },
        { 20.0f, 158.0f },
        { 54.0f, 315.0f },
        { 72.0f, 179.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { 424.0f, 12.0f },
        { 408.0f, 62.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
    },
    {
        { 178.0f, 277.0f },
        { 163.0f, 228.0f },
        { 208.0f, 185.0f },
        { 191.0f, 137.0f },
        { 207.0f, 119.0f },
        { 262.0f, 93.0f },
        { 267.0f, 117.0f },
        { 269.0f, 204.0f },
        { 320.0f, 186.0f },
        { 305.0f, 158.0f },
        { 275.0f, 268.0f },
        { 80.0f, 239.0f },
        { 33.0f, 184.0f },
        { 62.0f, 302.0f },
        { 76.0f, 200.0f },
        { 414.0f, 144.0f },
        { 398.0f, 116.0f },
        { 417.0f, 343.0f },
        { 411.0f, 28.0f },
        { 339.0f, 74.0f },
        { 328.0f, 111.0f },
        { 143.0f, 9.0f },
        { 114.0f, 146.0f },
        { 309.0f, 332.0f },
        { 179.0f, 203.0f },
        { 228.0f, 37.0f },
        { 207.0f, 124.0f },
        { -1.0f, -1.0f },
        { 335.0f, 335.0f },
    },
};
Vec2 worldmap_screen_marker_positions[3][29] = {
    {
        { 155.0f, 384.0f },
        { 89.0f, 289.0f },
        { 168.0f, 206.0f },
        { 129.0f, 96.0f },
        { 187.0f, 74.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { 344.0f, 265.0f },
        { 415.0f, 199.0f },
        { 384.0f, 139.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
    },
    {
        { 220.0f, 308.0f },
        { 208.0f, 243.0f },
        { 254.0f, 189.0f },
        { 251.0f, 150.0f },
        { 264.0f, 94.0f },
        { 319.0f, 67.0f },
        { -1.0f, -1.0f },
        { 371.0f, 243.0f },
        { 416.0f, 193.0f },
        { 397.0f, 150.0f },
        { -1.0f, -1.0f },
        { 110.0f, 258.0f },
        { 47.0f, 183.0f },
        { 70.0f, 340.0f },
        { 106.0f, 204.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { 394.0f, 51.0f },
        { 419.0f, 91.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
        { -1.0f, -1.0f },
    },
    {
        { 189.0f, 306.0f },
        { 211.0f, 277.0f },
        { 227.0f, 217.0f },
        { 194.0f, 188.0f },
        { 220.0f, 148.0f },
        { 275.0f, 120.0f },
        { 292.0f, 169.0f },
        { 291.0f, 259.0f },
        { 340.0f, 240.0f },
        { 335.0f, 185.0f },
        { 292.0f, 324.0f },
        { 109.0f, 293.0f },
        { 51.0f, 208.0f },
        { 80.0f, 359.0f },
        { 104.0f, 229.0f },
        { 420.0f, 202.0f },
        { 426.0f, 141.0f },
        { 418.0f, 399.0f },
        { 416.0f, 83.0f },
        { 343.0f, 100.0f },
        { 347.0f, 142.0f },
        { 148.0f, 66.0f },
        { 116.0f, 174.0f },
        { 323.0f, 354.0f },
        { 185.0f, 235.0f },
        { 254.0f, 64.0f },
        { 220.0f, 148.0f },
        { -1.0f, -1.0f },
        { 359.0f, 388.0f },
    },
};
u8 worldmap_screen_cells_open[12][14] = { 0 };

extern const u8 lbl_802B2164[20];
extern const char worldmap_screen_init_path[];
extern s8 script_byte_variables[];
extern u32 event_flag_bits[];
extern void *resource_slot0;
extern void *resource_slot1;
extern void *resource_slot2;
extern void *resource_slot3;
extern Entity *player_actor;

extern const f32 lbl_803498C8;
extern const f32 lbl_803498CC;
extern const f32 lbl_803498D0;
extern const f32 lbl_803498D4;
extern const f32 lbl_803498D8;
extern const f32 lbl_803498DC;
extern const f32 lbl_803498E0;
extern const f32 lbl_803498E4;
extern const f32 lbl_803498E8;
extern const f32 lbl_803498EC;
extern const f32 lbl_803498F0;
extern const f32 lbl_803498F4;
extern const f32 lbl_803498F8;
extern const f32 lbl_80349908;
extern const f32 lbl_80349910;
extern const f32 lbl_80349918;
extern const f32 lbl_80349950;
extern const f32 lbl_80349954;
extern const f32 lbl_80349958;
extern const f32 lbl_8034995C;

extern void *file_load_whole(const char *path);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void arena_free_list0_clone(void *value);
extern void worldmap_grid_edges_build(u16 mode);
extern void worldmap_hotspots_refresh(void);
extern void worldmap_points_copy(s16 mode);
extern s32 worldmap_cell_state_masked_at(s32 mode, f32 x, f32 y);

void worldmap_screen_init(void)
{
    u8 categories[17] = {
        0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1
    };
    s16 i;
    s16 j;
    s16 bit;
    s32 id;
    s32 mode;
    f32 anchor_x;
    f32 anchor_y;
    f32 scale;
    f32 original_y;
    f32 map_y;
    f32 map_x;

    worldmap_screen_state->stage_38 = script_byte_variables[6];
    worldmap_screen_state->selected_44 = worldmap_screen_stage_records[worldmap_screen_state->stage_38];
    worldmap_screen_state->category_3A = categories[worldmap_screen_state->stage_38];
    worldmap_screen_state->zero_18 = 0;

    switch (script_byte_variables[0x30]) {
    case 1:
        worldmap_screen_state->mode_00 = 2;
        break;
    case 2:
        worldmap_screen_state->mode_00 = 3;
        break;
    case 0:
    default:
        worldmap_screen_state->mode_00 = 1;
        break;
    }

    worldmap_screen_map_file = file_load_whole(worldmap_screen_init_path);
    memcpy(worldmap_screen_state->map_47C, worldmap_screen_map_file, 0x7E0);
    arena_free_list0_clone(worldmap_screen_map_file);

    bit = 0;
    for (i = 11; i >= 0; i--) {
        j = 13;
        while (j >= 0) {
            id = bit + 0x520;
            worldmap_screen_cells_open[i][j] =
                (event_flag_bits[(u32)id >> 5] & (1U << (id & 31))) != 0;
            j--;
            bit++;
        }
    }

    worldmap_grid_edges_build((u16)worldmap_screen_state->mode_00);

    worldmap_screen_slot_model = 0;
    if (worldmap_screen_state->category_3A == 0) {
        if (resource_slot0 != 0) {
            worldmap_screen_slot_model = resource_slot0;
        } else if (resource_slot1 != 0) {
            worldmap_screen_slot_model = resource_slot1;
        }
        if (worldmap_screen_slot_model == 0) {
            if (resource_slot2 != 0) {
                worldmap_screen_slot_model = resource_slot2;
            } else if (resource_slot3 != 0) {
                worldmap_screen_slot_model = resource_slot3;
            }
        }
    } else {
        if (resource_slot2 != 0) {
            worldmap_screen_slot_model = resource_slot2;
        } else if (resource_slot3 != 0) {
            worldmap_screen_slot_model = resource_slot3;
        }
        if (worldmap_screen_slot_model == 0) {
            if (resource_slot0 != 0) {
                worldmap_screen_slot_model = resource_slot0;
            } else if (resource_slot1 != 0) {
                worldmap_screen_slot_model = resource_slot1;
            }
        }
    }

    mode = worldmap_screen_state->mode_00;
    switch (mode) {
    case 1:
        scale = lbl_803498C8;
        anchor_x = lbl_803498CC;
        anchor_y = lbl_803498D0;
        break;
    case 2:
        scale = lbl_803498D4;
        anchor_x = lbl_803498D8;
        anchor_y = lbl_803498DC;
        break;
    case 3:
        scale = lbl_803498E0;
        anchor_x = lbl_803498E4;
        anchor_y = lbl_803498DC;
        break;
    }

    {
        s16 route;

        route = mode <= 0 ? 0 : (s16)(mode - 1);
        for (i = 0; i < 29; i++) {
            worldmap_screen_state->points_334[i].x =
                worldmap_screen_hotspot_points[route][i].x + lbl_80349908;
            worldmap_screen_state->points_334[i].y =
                worldmap_screen_hotspot_points[route][i].y + lbl_80349950;
        }
    }

    worldmap_hotspots_refresh();

    original_y = player_actor->z_40;
    map_y = original_y;
    map_x = player_actor->x_38;
    if (worldmap_screen_state->mode_00 == 3 &&
        original_y < lbl_803498E8 && original_y > lbl_803498EC) {
        map_y = lbl_803498F0 + (lbl_803498F0 + original_y);
    }

    worldmap_screen_state->raw_x_3C =
        (s32)(anchor_x - (map_x / scale - lbl_803498F4) - lbl_803498F8);
    worldmap_screen_state->raw_y_40 =
        (s32)(anchor_y - (map_y / scale - lbl_803498F4) - lbl_803498F4);

    if (worldmap_screen_state->mode_00 == 3) {
        if (worldmap_screen_state->raw_x_3C < 36) {
            worldmap_screen_state->raw_x_3C = 36;
        } else if (worldmap_screen_state->raw_x_3C > 484) {
            worldmap_screen_state->raw_x_3C = 484;
        }
        if (worldmap_screen_state->raw_y_40 < 52) {
            worldmap_screen_state->raw_y_40 = 52;
        } else if (worldmap_screen_state->raw_y_40 > 436) {
            worldmap_screen_state->raw_y_40 = 436;
        }
    }

    worldmap_screen_state->edge_flags_20 = 0;
    worldmap_screen_state->adjusted_x_24 = worldmap_screen_state->raw_x_3C;
    worldmap_screen_state->adjusted_y_28 = worldmap_screen_state->raw_y_40;

    if (worldmap_screen_state->raw_x_3C < 36) {
        worldmap_screen_state->adjusted_x_24 = 28;
        worldmap_screen_state->edge_flags_20 |= 1;
    } else if (worldmap_screen_state->raw_x_3C > 484) {
        worldmap_screen_state->adjusted_x_24 = 476;
        worldmap_screen_state->edge_flags_20 |= 2;
    }
    if (worldmap_screen_state->raw_y_40 < 52) {
        worldmap_screen_state->adjusted_y_28 = 44;
        worldmap_screen_state->edge_flags_20 |= 4;
    } else if (worldmap_screen_state->raw_y_40 > 436) {
        worldmap_screen_state->adjusted_y_28 = 428;
        worldmap_screen_state->edge_flags_20 |= 8;
    }

    worldmap_screen_state->row_14 = (s32)(
        lbl_80349918 +
        ((lbl_80349954 + player_actor->y_3C) - lbl_80349958) /
            lbl_8034995C);
    if (worldmap_screen_state->row_14 >= 10) {
        worldmap_screen_state->row_14 = 10;
    }

    if (worldmap_screen_state->edge_flags_20 == 0) {
        worldmap_screen_state->current_x_0C = worldmap_screen_state->raw_x_3C;
        worldmap_screen_state->current_y_10 = worldmap_screen_state->raw_y_40;
    } else {
        worldmap_screen_state->current_x_0C = 272;
        worldmap_screen_state->current_y_10 = 228;
    }

    worldmap_points_copy(0);
    worldmap_screen_state->status_2C = 0;
    worldmap_screen_state->status_2E = 0;
    worldmap_screen_state->cell_1C = worldmap_cell_state_masked_at(
        worldmap_screen_state->mode_00,
        (f32)worldmap_screen_state->current_x_0C,
        (f32)worldmap_screen_state->current_y_10);
    worldmap_screen_state->cell_36 = worldmap_screen_state->cell_1C;
    worldmap_sprite_rotation = lbl_80349910;
}
