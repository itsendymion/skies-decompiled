typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct CameraOwner {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
} CameraOwner;

typedef struct CameraState {
    u8 pad_00[0x48];
    void *resource_48;
    u8 pad_4C[0xC10];
    u32 fade_0C5C;
    u8 pad_0C60[0x4C];
    u32 fade4_0CAC;
    u8 pad_0CB0[0x4C];
    u32 fade8_0CFC;
    u8 pad_0D00[0xEC];
    void *archive_0DEC;
    void *fade_data_0DF0;
    void *fade_data_0DF4;
    void *fade_data_0DF8;
} CameraState;

typedef struct ResourceHolder {
    u8 pad_00[0x20];
    void *resource_20;
} ResourceHolder;

typedef struct ResourceOwner {
    u8 pad_00[4];
    ResourceHolder *holder_04;
} ResourceOwner;

extern CameraOwner *worldmap_screen_node;
extern CameraState *worldmap_screen_state;
extern void *worldmap_screen_model;
extern void *worldmap_screen_slot_model;
extern s32 worldmap_screen_open;
extern s32 screen_fading;
extern s32 reset_in_progress;

extern const f32 lbl_80349910;
extern const f32 lbl_80349918;
extern const f32 lbl_8034991C;
extern const f32 lbl_80349920;
extern const f32 lbl_80349924;
extern const f32 lbl_80349928;
extern const f32 lbl_8034992C;
extern const char worldmap_screen_path[];

extern void worldmap_screen_init(void);
extern s32 worldmap_cursor_move_by_stick(void);
extern void worldmap_points_copy(s16 mode);
extern void worldmap_screen_draw(void);
extern void stepped_values_start_one(void *record, u32 duration, s32 delay, f32 start, f32 end);
extern void stepped_values_start_four(void *record, u32 duration, s32 delay,
                        f32 start_x, f32 start_y, f32 start_z, f32 start_w,
                        f32 end_x, f32 end_y, f32 end_z, f32 end_w);
extern void *model_load_with_textures(void *value);
extern void *texture_cache_register_list(void *value);
extern void *archive_load_whole(const char *path);
extern void *archive_member_data(void *archive, s32 index);
extern void *arena_allocate_tracked(u32 size);
extern void sprite_file_index(void *object, void *entry);
extern void menu_sprite_model_load(void);
extern void fade_set_black_now(void);
extern void fade_start_from_black(f32 value);
extern void fade_start_to_black(f32 value);
extern void arena_free_list0_clone(void *value);
extern void texture_cache_release_list(void *value, s32 mode);

void worldmap_screen_task(void)
{
    s16 update;
    s32 state;
    f32 value_20;
    f32 value_28;

    update = 0;
    state = worldmap_screen_node->state_19;

    switch (state) {
    case 0:
    case 0xFE:
        worldmap_screen_init();
        stepped_values_start_one(&worldmap_screen_state->fade_0C5C, 0x2D, 0,
                    lbl_80349918, lbl_8034991C);
        worldmap_screen_state->fade_0C5C |= 2;
        worldmap_screen_state->fade_0C5C |= 4;
        value_20 = lbl_80349920;
        value_28 = lbl_80349928;
        stepped_values_start_four(&worldmap_screen_state->fade4_0CAC, 0x1E, 0,
                    lbl_80349918, value_20,
                    value_20, value_20,
                    lbl_80349924, value_28,
                    value_28, value_28);
        worldmap_screen_state->fade4_0CAC |= 2;
        worldmap_screen_state->fade4_0CAC |= 4;
        stepped_values_start_one(&worldmap_screen_state->fade8_0CFC, 1, 0,
                    lbl_80349910, lbl_80349910);
        stepped_values_start_one((u8 *)worldmap_screen_state + 0xD4C, 1, 0,
                    lbl_80349910, lbl_80349910);
        stepped_values_start_one((u8 *)worldmap_screen_state + 0xD9C, 1, 0,
                    lbl_80349910, lbl_80349910);
        worldmap_screen_model = model_load_with_textures(worldmap_screen_state->resource_48);
        texture_cache_register_list(((ResourceOwner *)worldmap_screen_model)->holder_04->resource_20);
        worldmap_screen_state->archive_0DEC = archive_load_whole(worldmap_screen_path);
        worldmap_screen_state->fade_data_0DF0 = arena_allocate_tracked(0x14);
        sprite_file_index(worldmap_screen_state->fade_data_0DF0,
                    archive_member_data(worldmap_screen_state->archive_0DEC, 0));
        worldmap_screen_state->fade_data_0DF4 = arena_allocate_tracked(0x14);
        sprite_file_index(worldmap_screen_state->fade_data_0DF4,
                    archive_member_data(worldmap_screen_state->archive_0DEC, 1));
        worldmap_screen_state->fade_data_0DF8 = arena_allocate_tracked(0x14);
        sprite_file_index(worldmap_screen_state->fade_data_0DF8,
                    archive_member_data(worldmap_screen_state->archive_0DEC, 2));
        menu_sprite_model_load();
        fade_set_black_now();
        fade_start_from_black(lbl_8034992C);
        worldmap_screen_open = 1;
        worldmap_screen_node->state_19 = 1;
        break;
    case 1:
        update = 1;
        if (screen_fading == 1) {
            break;
        }
        worldmap_screen_node->state_19 = 2;
        break;
    case 2:
        update = 1;
        if (worldmap_cursor_move_by_stick() == -1) {
            break;
        }
        worldmap_screen_node->state_19 = 3;
        break;
    case 3:
        update = 1;
        fade_start_to_black(lbl_8034992C);
        worldmap_screen_node->state_19 = 4;
        break;
    case 4:
        update = 1;
        if (screen_fading == 1) {
            break;
        }
        worldmap_screen_node->state_19 = 5;
        break;
    case 5:
    case 0xFF:
        if (worldmap_screen_state->fade_data_0DF0 != 0) {
            arena_free_list0_clone(worldmap_screen_state->fade_data_0DF0);
            worldmap_screen_state->fade_data_0DF0 = 0;
        }
        if (worldmap_screen_state->fade_data_0DF4 != 0) {
            arena_free_list0_clone(worldmap_screen_state->fade_data_0DF4);
            worldmap_screen_state->fade_data_0DF4 = 0;
        }
        if (worldmap_screen_state->fade_data_0DF8 != 0) {
            arena_free_list0_clone(worldmap_screen_state->fade_data_0DF8);
            worldmap_screen_state->fade_data_0DF8 = 0;
        }
        if (worldmap_screen_state->archive_0DEC != 0) {
            arena_free_list0_clone(worldmap_screen_state->archive_0DEC);
            worldmap_screen_state->archive_0DEC = 0;
        }
        if (worldmap_screen_model != 0) {
            texture_cache_release_list(((ResourceOwner *)worldmap_screen_model)->holder_04->resource_20, 1);
            arena_free_list0_clone(worldmap_screen_model);
            worldmap_screen_model = 0;
        }
        if (worldmap_screen_slot_model != 0) {
            worldmap_screen_slot_model = 0;
        }
        worldmap_points_copy(1);
        menu_sprite_model_release();
        worldmap_screen_open = 0;
        worldmap_screen_node->flags_18 |= 0x40;
        worldmap_screen_node = 0;
        break;
    default:
        break;
    }

    if (reset_in_progress != 1 && update == 1) {
        worldmap_screen_draw();
    }
}
