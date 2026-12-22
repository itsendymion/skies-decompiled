typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleDrawCycleSceneVec3 {
    f32 x;
    f32 y;
    f32 z;
} TitleDrawCycleSceneVec3;

typedef struct TitleDrawCycleSceneColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} TitleDrawCycleSceneColor;

typedef struct TitleDrawCycleSceneCamera {
    TitleDrawCycleSceneVec3 origin_00;
    TitleDrawCycleSceneVec3 offset_0C;
    s16 angle_18;
    s16 sound_1A;
    u32 mode_1C;
} TitleDrawCycleSceneCamera;

typedef struct TitleDrawCycleSceneVectorTween {
    u32 active;
    f32 start[4];
    f32 end[4];
    f32 step[4];
    f32 current[4];
    u32 duration;
    u32 elapsed;
    s32 delay;
} TitleDrawCycleSceneVectorTween;

typedef struct TitleDrawCycleSceneScalarTween {
    u32 active;
    f32 start;
    u8 pad_08[0xC];
    f32 end;
    u8 pad_18[0xC];
    f32 step;
    u8 pad_28[0xC];
    f32 current;
    u8 pad_38[0xC];
    u32 duration;
    u32 elapsed;
    s32 delay;
} TitleDrawCycleSceneScalarTween;

typedef struct TitleDrawCycleSceneTweenPair {
    TitleDrawCycleSceneVectorTween vector;
    TitleDrawCycleSceneScalarTween scalar;
} TitleDrawCycleSceneTweenPair;

typedef struct TitleDrawCycleSceneMesh {
    u8 pad_00[8];
    u8 data_08[1];
} TitleDrawCycleSceneMesh;

typedef struct TitleDrawCycleSceneModel {
    TitleDrawCycleSceneMesh *mesh_00;
    u8 pad_04[4];
    u8 texture_08[1];
} TitleDrawCycleSceneModel;

typedef struct TitleDrawCycleSceneModelHolder {
    u8 pad_00[4];
    TitleDrawCycleSceneModel *model_04;
} TitleDrawCycleSceneModelHolder;

typedef struct TitleDrawCycleSceneEntry {
    u8 pad_00[0x14];
    TitleDrawCycleSceneModelHolder *holder_14;
    u8 pad_18[0x2C];
    TitleDrawCycleSceneVec3 position_44;
    u8 pad_50[0x18];
} TitleDrawCycleSceneEntry;

typedef struct TitleDrawCycleSceneEntryTable {
    u8 pad_00[4];
    TitleDrawCycleSceneEntry *entries_04;
} TitleDrawCycleSceneEntryTable;

typedef struct TitleDrawCycleScenePlacement {
    TitleDrawCycleSceneVec3 rotation_00;
    TitleDrawCycleSceneVec3 position_0C;
    u8 pad_18[4];
} TitleDrawCycleScenePlacement;

typedef struct TitleDrawCycleSceneRoot {
    u8 pad_000[0x40];
    TitleDrawCycleScenePlacement placements_040[3];
    u8 pad_094[0x34];
    TitleDrawCycleSceneVec3 eye_0C8;
    f32 zoom_0D4;
    f32 lift_0D8;
    TitleDrawCycleSceneVec3 target_0DC;
    u8 pad_0E8[0xE];
    u16 selected_0F6;
    u8 kinds_0F8[8];
    f32 fade_100;
    u8 pad_104[0x1B4];
    TitleDrawCycleSceneTweenPair tweens_2B8;
    TitleDrawCycleSceneEntryTable *table_358;
} TitleDrawCycleSceneRoot;

extern TitleDrawCycleSceneRoot *title_screen_root;
extern TitleDrawCycleSceneCamera camera_view;
extern const f32 lbl_8034C640;

extern void title_day_night_cycle(TitleDrawCycleSceneRoot *root);
extern void chunk_cpu_set_control_flags(s32 value);
extern void camera_reset_view_from_eye(void *camera);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_camera_clear_view_slot(void);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_texture_select_list(void *texture);
extern void chunk_cpu_set_forced_strip_flags(s32 first, s32 second);
extern void render_set_blend_side(s32 index, s32 value);
extern void chunk_cpu_set_four_values(TitleDrawCycleSceneColor *color);
extern void chunk_cpu_draw_tree_effect(void *mesh);
extern void render_matrix_pop(void);
extern s32 disc_error_read_latch(void);
extern void disc_error_clear_latch(void);
extern void stepped_values_advance_four(void *tween);
extern void simple_light2_set_direction(f32 x, f32 y, f32 z);
extern void simple_light2_set_gains(f32 zoom, f32 lift);
extern void simple_light2_set_colour(f32 x, f32 y, f32 z);
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);

/* Matching-only emission-order aid: title_day_night_cycle's `limits` initialiser image
 * opens the translation unit's literal pool (`lbl_802D9688`) ahead of this
 * function's three colour initialisers, which retail addresses as pool + 0x14.
 * This unit owns the whole pool (the sibling's text precedes this function's
 * image in retail, so the pool cannot be split between the two units); the
 * function selector drops this accessor's text. */
static const u32 fn_802297C4_pool_head[5] = { 0, 780, 240, 780, 270 };

const u32 *fn_802297C4_pool(void)
{
    return fn_802297C4_pool_head;
}

void title_draw_cycle_scene(void)
{
    TitleDrawCycleSceneColor base = { 0.0f, 0.0f, 0.0f, 0.0f };
    TitleDrawCycleSceneColor dim = { 0.0f, 0.0f, 0.0f, 0.0f };
    TitleDrawCycleSceneColor lit = { 0.0f, 0.0f, 0.0f, 0.0f };
    u8 *texture;
    u8 *mesh_data;
    TitleDrawCycleSceneEntry *entries;
    TitleDrawCycleSceneEntry *entry;
    u8 *data;
    TitleDrawCycleSceneTweenPair *tweens;
    s32 i;
    s32 offset;

    title_day_night_cycle(title_screen_root);
    chunk_cpu_set_control_flags(0xB28);
    camera_view.origin_00.x = 0.0f;
    camera_view.origin_00.y = -15.63f;
    camera_view.origin_00.z = 584.51f;
    camera_view.offset_0C.x = 0.0f;
    camera_view.offset_0C.y = -6.0f;
    camera_view.offset_0C.z = 1.0f;
    camera_reset_view_from_eye(&camera_view);

    for (i = 1; i >= 0; i--) {
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        entry = &title_screen_root->table_358->entries_04[title_screen_root->kinds_0F8[i]];
        texture = entry->holder_14->model_04->texture_08;
        mesh_data = entry->holder_14->model_04->mesh_00->data_08;
        render_camera_clear_view_slot();
        render_matrix_translate(0, entry->position_44.x, entry->position_44.y, entry->position_44.z + lbl_8034C640);
        render_texture_select_list(texture);
        if (i == title_screen_root->selected_0F6) {
            chunk_cpu_set_forced_strip_flags(-1, 0x900);
            render_set_blend_side(0, 10);
            render_set_blend_side(1, 10);
            lit.r = title_screen_root->fade_100;
            chunk_cpu_set_four_values(&lit);
        } else {
            chunk_cpu_set_forced_strip_flags(-0x801, 0x100);
            render_set_blend_side(0, 8);
            render_set_blend_side(1, 6);
            chunk_cpu_set_four_values(&dim);
        }
        chunk_cpu_draw_tree_effect(mesh_data);
        render_matrix_pop();
    }

    chunk_cpu_set_forced_strip_flags(-0x101, 0x800);
    chunk_cpu_set_four_values(&base);
    render_set_blend_side(0, 8);
    render_set_blend_side(1, 6);
    title_screen_root->placements_040[0].position_0C.z += 1.0f;
    title_screen_root->placements_040[1].position_0C.z += 1.0f;
    title_screen_root->placements_040[2].position_0C.z += 1.0f;
    if (disc_error_read_latch() != 0) {
        title_screen_root->placements_040[0].position_0C.z = -700.0f;
        title_screen_root->placements_040[1].position_0C.z = -3100.0f;
        title_screen_root->placements_040[2].position_0C.z = -5500.0f;
        disc_error_clear_latch();
    }
    tweens = &title_screen_root->tweens_2B8;
    stepped_values_advance_four(&tweens->vector);
    title_screen_root->lift_0D8 = tweens->vector.current[0];
    title_screen_root->target_0DC.x = tweens->vector.current[1];
    title_screen_root->target_0DC.y = tweens->vector.current[2];
    title_screen_root->target_0DC.z = tweens->vector.current[3];
    stepped_values_advance_four(&tweens->scalar);
    title_screen_root->zoom_0D4 = tweens->scalar.current;
    simple_light2_set_direction(title_screen_root->eye_0C8.x, title_screen_root->eye_0C8.y, title_screen_root->eye_0C8.z);
    simple_light2_set_gains(title_screen_root->zoom_0D4, title_screen_root->lift_0D8);
    simple_light2_set_colour(title_screen_root->target_0DC.x, title_screen_root->target_0DC.y, title_screen_root->target_0DC.z);
    camera_view.origin_00.x = 0.0f;
    camera_view.origin_00.y = -113.63f;
    camera_view.origin_00.z = 376.51f;
    camera_view.offset_0C.x = 0.0f;
    camera_view.offset_0C.y = 29.03f;
    camera_view.offset_0C.z = -574.0f;
    camera_view.sound_1A = 0x2AAA;
    camera_view.mode_1C = 2;
    camera_reset_view_from_eye(&camera_view);
    render_set_depth_test(1, 7, 0);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    entries = title_screen_root->table_358->entries_04;
    for (i = 0; i < 3; i++) {
        render_camera_clear_view_slot();
        render_matrix_translate(0, title_screen_root->placements_040[i].position_0C.x, title_screen_root->placements_040[i].position_0C.y,
                    title_screen_root->placements_040[i].position_0C.z);
        render_matrix_rotate_zyx(0, (s32)title_screen_root->placements_040[i].rotation_00.x, (s32)title_screen_root->placements_040[i].rotation_00.y,
                    (s32)title_screen_root->placements_040[i].rotation_00.z);
        render_matrix_scale(0, 1.0f, 1.0f, 1.0f);
        data = entries->holder_14->model_04->mesh_00->data_08;
        render_texture_select_list(entries->holder_14->model_04->texture_08);
        chunk_cpu_draw_tree_effect(data);
    }
    render_matrix_pop();
    render_set_depth_test(1, 3, 1);
}
