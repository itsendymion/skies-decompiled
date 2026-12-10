typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn802297C4Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn802297C4Vec3;

typedef struct Fn802297C4Color {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} Fn802297C4Color;

typedef struct Fn802297C4Camera {
    Fn802297C4Vec3 origin_00;
    Fn802297C4Vec3 offset_0C;
    s16 angle_18;
    s16 sound_1A;
    u32 mode_1C;
} Fn802297C4Camera;

typedef struct Fn802297C4VectorTween {
    u32 active;
    f32 start[4];
    f32 end[4];
    f32 step[4];
    f32 current[4];
    u32 duration;
    u32 elapsed;
    s32 delay;
} Fn802297C4VectorTween;

typedef struct Fn802297C4ScalarTween {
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
} Fn802297C4ScalarTween;

typedef struct Fn802297C4TweenPair {
    Fn802297C4VectorTween vector;
    Fn802297C4ScalarTween scalar;
} Fn802297C4TweenPair;

typedef struct Fn802297C4Mesh {
    u8 pad_00[8];
    u8 data_08[1];
} Fn802297C4Mesh;

typedef struct Fn802297C4Model {
    Fn802297C4Mesh *mesh_00;
    u8 pad_04[4];
    u8 texture_08[1];
} Fn802297C4Model;

typedef struct Fn802297C4ModelHolder {
    u8 pad_00[4];
    Fn802297C4Model *model_04;
} Fn802297C4ModelHolder;

typedef struct Fn802297C4Entry {
    u8 pad_00[0x14];
    Fn802297C4ModelHolder *holder_14;
    u8 pad_18[0x2C];
    Fn802297C4Vec3 position_44;
    u8 pad_50[0x18];
} Fn802297C4Entry;

typedef struct Fn802297C4EntryTable {
    u8 pad_00[4];
    Fn802297C4Entry *entries_04;
} Fn802297C4EntryTable;

typedef struct Fn802297C4Placement {
    Fn802297C4Vec3 rotation_00;
    Fn802297C4Vec3 position_0C;
    u8 pad_18[4];
} Fn802297C4Placement;

typedef struct Fn802297C4Root {
    u8 pad_000[0x40];
    Fn802297C4Placement placements_040[3];
    u8 pad_094[0x34];
    Fn802297C4Vec3 eye_0C8;
    f32 zoom_0D4;
    f32 lift_0D8;
    Fn802297C4Vec3 target_0DC;
    u8 pad_0E8[0xE];
    u16 selected_0F6;
    u8 kinds_0F8[8];
    f32 fade_100;
    u8 pad_104[0x1B4];
    Fn802297C4TweenPair tweens_2B8;
    Fn802297C4EntryTable *table_358;
} Fn802297C4Root;

extern Fn802297C4Root *lbl_8034784C;
extern Fn802297C4Camera camera_view;
extern const f32 lbl_8034C640;

extern void title_day_night_cycle(Fn802297C4Root *root);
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
extern void chunk_cpu_set_four_values(Fn802297C4Color *color);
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
    Fn802297C4Color base = { 0.0f, 0.0f, 0.0f, 0.0f };
    Fn802297C4Color dim = { 0.0f, 0.0f, 0.0f, 0.0f };
    Fn802297C4Color lit = { 0.0f, 0.0f, 0.0f, 0.0f };
    u8 *texture;
    u8 *mesh_data;
    Fn802297C4Entry *entries;
    Fn802297C4Entry *entry;
    u8 *data;
    Fn802297C4TweenPair *tweens;
    s32 i;
    s32 offset;

    title_day_night_cycle(lbl_8034784C);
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
        entry = &lbl_8034784C->table_358->entries_04[lbl_8034784C->kinds_0F8[i]];
        texture = entry->holder_14->model_04->texture_08;
        mesh_data = entry->holder_14->model_04->mesh_00->data_08;
        render_camera_clear_view_slot();
        render_matrix_translate(0, entry->position_44.x, entry->position_44.y, entry->position_44.z + lbl_8034C640);
        render_texture_select_list(texture);
        if (i == lbl_8034784C->selected_0F6) {
            chunk_cpu_set_forced_strip_flags(-1, 0x900);
            render_set_blend_side(0, 10);
            render_set_blend_side(1, 10);
            lit.r = lbl_8034784C->fade_100;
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
    lbl_8034784C->placements_040[0].position_0C.z += 1.0f;
    lbl_8034784C->placements_040[1].position_0C.z += 1.0f;
    lbl_8034784C->placements_040[2].position_0C.z += 1.0f;
    if (disc_error_read_latch() != 0) {
        lbl_8034784C->placements_040[0].position_0C.z = -700.0f;
        lbl_8034784C->placements_040[1].position_0C.z = -3100.0f;
        lbl_8034784C->placements_040[2].position_0C.z = -5500.0f;
        disc_error_clear_latch();
    }
    tweens = &lbl_8034784C->tweens_2B8;
    stepped_values_advance_four(&tweens->vector);
    lbl_8034784C->lift_0D8 = tweens->vector.current[0];
    lbl_8034784C->target_0DC.x = tweens->vector.current[1];
    lbl_8034784C->target_0DC.y = tweens->vector.current[2];
    lbl_8034784C->target_0DC.z = tweens->vector.current[3];
    stepped_values_advance_four(&tweens->scalar);
    lbl_8034784C->zoom_0D4 = tweens->scalar.current;
    simple_light2_set_direction(lbl_8034784C->eye_0C8.x, lbl_8034784C->eye_0C8.y, lbl_8034784C->eye_0C8.z);
    simple_light2_set_gains(lbl_8034784C->zoom_0D4, lbl_8034784C->lift_0D8);
    simple_light2_set_colour(lbl_8034784C->target_0DC.x, lbl_8034784C->target_0DC.y, lbl_8034784C->target_0DC.z);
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
    entries = lbl_8034784C->table_358->entries_04;
    for (i = 0; i < 3; i++) {
        render_camera_clear_view_slot();
        render_matrix_translate(0, lbl_8034784C->placements_040[i].position_0C.x, lbl_8034784C->placements_040[i].position_0C.y,
                    lbl_8034784C->placements_040[i].position_0C.z);
        render_matrix_rotate_zyx(0, (s32)lbl_8034784C->placements_040[i].rotation_00.x, (s32)lbl_8034784C->placements_040[i].rotation_00.y,
                    (s32)lbl_8034784C->placements_040[i].rotation_00.z);
        render_matrix_scale(0, 1.0f, 1.0f, 1.0f);
        data = entries->holder_14->model_04->mesh_00->data_08;
        render_texture_select_list(entries->holder_14->model_04->texture_08);
        chunk_cpu_draw_tree_effect(data);
    }
    render_matrix_pop();
    render_set_depth_test(1, 3, 1);
}
