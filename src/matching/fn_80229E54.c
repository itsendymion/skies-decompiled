typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed char s8;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Placement {
    Vec3 rotation_00;
    Vec3 position_0C;
    u8 pad_18[4];
} Placement;

typedef struct VectorTween {
    u32 active;
    f32 start[4];
    f32 end[4];
    f32 step[4];
    f32 current[4];
    u32 duration;
    u32 elapsed;
    s32 delay;
} VectorTween;

typedef struct ScalarTween {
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
} ScalarTween;

typedef struct TweenPair {
    VectorTween vector;
    ScalarTween scalar;
} TweenPair;

typedef struct TextureOwner {
    u8 pad_00[0x20];
    void *textures_20;
} TextureOwner;

typedef struct SingleResource {
    u8 pad_00[4];
    TextureOwner *owner_04;
} SingleResource;

typedef struct Model {
    void *mesh_00;
    u8 pad_04[4];
    u8 textures_08[1];
} Model;

typedef struct ModelHolder {
    u8 pad_00[4];
    Model *model_04;
} ModelHolder;

typedef struct Entry {
    u8 pad_00[0x14];
    ModelHolder *holder_14;
    u8 pad_18[0x50];
} Entry;

typedef struct EntryTable {
    u8 pad_00[4];
    Entry *entries_04;
} EntryTable;

typedef struct TitleScene {
    u8 pad_00[4];
    Placement placements_04[3];
    u8 pad_58[0x34];
} TitleScene;

typedef struct TitleCycle {
    u16 mode_00;
    u16 selected_02;
    u8 current_04;
    u8 next_05;
    s16 timer_06;
    u8 pad_08[4];
    f32 progress_0C;
    u8 pad_10[4];
    u32 field_14;
    u32 field_18;
    u8 flags_1C;
    u8 pad_1D[0x17];
} TitleCycle;

typedef struct TitleAnimation {
    ScalarTween slots[5];
    TweenPair tweens;
} TitleAnimation;

typedef struct TitleState {
    u8 pad_00[2];
    u8 field_02;
    u8 pad_03[5];
    f32 field_08;
    s32 field_0C;
    f32 field_10;
    s32 field_14;
    s8 kind_18;
    u8 pad_19[0x1B];
    f32 field_34;
    s8 page_38;
    u8 pad_39[3];
    TitleScene scene_3C;
    Vec3 eye_C8;
    f32 zoom_D4;
    f32 lift_D8;
    Vec3 target_DC;
    Vec3 scale_E8;
    TitleCycle cycle_F4;
    TitleAnimation animation_128;
    EntryTable *table_358;
    SingleResource *single_35C;
} TitleState;

typedef struct Scene {
    u8 pad_00[0x0C];
    s32 mode_0C;
} Scene;

extern TitleState *title_screen_root;
extern Scene main_mode_states;
extern u32 title_stream_handle;
extern s32 title_music_failed;
extern u32 title_stream_milliseconds;
extern u32 title_stream_start_tick;
/* Title presets (writable .data): four targets plus a zoom per cycle step. */
extern f32 title_day_night_keys[4][5];
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C654;
extern const f32 lbl_8034C66C;
extern const f32 lbl_8034C670;
extern const f32 lbl_8034C674;
extern const f32 lbl_8034C688;

extern void controller_store_flag_word(s32 value);
extern u32 OSGetTick(void);
extern void fade_restart_with_idle_dimmer(void);
extern void fade_clear_now(void);
extern void fade_set_black_now(void);
extern void fade_start_from_black(f32 value);
extern void task_run_scheduler_pass(void);
extern void *arena_allocate_tracked(u32 size);
extern void *memset(void *destination, int value, u32 size);
extern EntryTable *model_file_load_and_relocate(const char *name);
extern s32 texture_cache_register_list(void *table);
extern void stepped_values_start_four(VectorTween *tween, u32 duration, s32 delay,
                        f32 start_x, f32 start_y, f32 start_z, f32 start_w,
                        f32 end_x, f32 end_y, f32 end_z, f32 end_w);
extern void stepped_values_advance_four(void *tween);
extern void stepped_values_start_one(ScalarTween *tween, u32 duration, s32 delay,
                        f32 start, f32 end);
extern void camera_set_default_projection(void);
extern SingleResource *model_load_with_textures(const char *name);
extern void sound_bank_load_and_wait(const char *name);
extern u32 audio_stream_request_mode1(u32 mode, u32 rate, u32 channels, u32 arg3, u32 arg4, u32 arg5,
                       const char *path, u32 size);
extern void audio_stream_start_by_handle(u32 handle);
extern void memory_card_clear_channel_flags(void);

/* Matching-only emission-order aid: the unit's .rodata pool (retail
 * lbl_802D9688) opens with title_day_night_cycle's limits image, title_draw_cycle_scene's three
 * zero colours and two earlier functions' strings ahead of this function's
 * strings (retail pool + 0x60/0x74/0x88); dropped by the selector. */
static const u32 pool_limits[5] = { 0, 780, 240, 780, 270 };
static const f32 pool_colours[3][4] = { { 0.0f, 0.0f, 0.0f, 0.0f },
                                         { 0.0f, 0.0f, 0.0f, 0.0f },
                                         { 0.0f, 0.0f, 0.0f, 0.0f } };

const void *fn_80229E54_pool(s32 which)
{
    if (which == 0) {
        return pool_limits;
    }
    if (which == 1) {
        return pool_colours;
    }
    if (which == 2) {
        return "ME201A.sct";
    }
    return "/sound/m02s.p16";
}

void title_screen_setup(void)
{
    TweenPair *tweens;
    u32 handle;
    s32 i;

    controller_store_flag_word(0);
    title_stream_milliseconds = 0;
    title_stream_start_tick = OSGetTick();
    fade_restart_with_idle_dimmer();
    fade_clear_now();
    fade_set_black_now();
    fade_start_from_black(lbl_8034C654);
    task_run_scheduler_pass();

    title_screen_root = arena_allocate_tracked(sizeof(TitleState));
    title_screen_root->field_02 = 0;
    memset(&title_screen_root->cycle_F4, 0, sizeof(TitleCycle));
    title_screen_root->table_358 = model_file_load_and_relocate("/title/title0.mld");
    for (i = 0; i < 5; i++) {
        texture_cache_register_list(title_screen_root->table_358->entries_04[i].holder_14->model_04->textures_08);
    }

    memset(&title_screen_root->scene_3C, 0, sizeof(TitleScene));
    memset(&title_screen_root->cycle_F4, 0, sizeof(TitleCycle));
    memset(&title_screen_root->animation_128, 0, sizeof(TitleAnimation));

    title_screen_root->scene_3C.placements_04[0].position_0C.z = lbl_8034C66C;
    title_screen_root->scene_3C.placements_04[1].position_0C.z = lbl_8034C670;
    title_screen_root->scene_3C.placements_04[2].position_0C.z = lbl_8034C674;
    title_screen_root->page_38 = 1;
    if (title_screen_root->page_38 < 0 || title_screen_root->page_38 > 4) {
        title_screen_root->page_38 = 1;
    }

    title_screen_root->cycle_F4.selected_02 = 0;
    title_screen_root->cycle_F4.current_04 = 4;
    title_screen_root->cycle_F4.next_05 = 1;
    title_screen_root->cycle_F4.progress_0C = lbl_8034C688;
    title_screen_root->cycle_F4.field_14 = 0;
    title_screen_root->cycle_F4.field_18 = 0;

    tweens = &title_screen_root->animation_128.tweens;
    stepped_values_start_four(&tweens->vector, 1, 0, lbl_8034C640, 0.0f, 0.0f, 0.0f,
                title_day_night_keys[0][0], title_day_night_keys[0][1],
                title_day_night_keys[0][2], title_day_night_keys[0][3]);
    stepped_values_advance_four(&tweens->vector);
    title_screen_root->lift_D8 = tweens->vector.current[0];
    title_screen_root->target_DC.x = tweens->vector.current[1];
    title_screen_root->target_DC.y = tweens->vector.current[2];
    title_screen_root->target_DC.z = tweens->vector.current[3];
    title_screen_root->scale_E8.x = lbl_8034C640;
    title_screen_root->scale_E8.y = lbl_8034C640;
    title_screen_root->scale_E8.z = lbl_8034C640;
    stepped_values_start_one(&tweens->scalar, 1, 0, lbl_8034C640, title_day_night_keys[0][4]);
    stepped_values_advance_four(&tweens->scalar);
    title_screen_root->zoom_D4 = tweens->scalar.current;

    title_screen_root->eye_C8.x = 0.0f;
    title_screen_root->eye_C8.y = 0.0f;
    title_screen_root->eye_C8.z = lbl_8034C640;
    title_screen_root->field_08 = lbl_8034C640;
    title_screen_root->field_0C = 1;
    title_screen_root->field_10 = lbl_8034C640;
    title_screen_root->field_14 = 0;
    title_screen_root->field_34 = 0.0f;
    title_screen_root->kind_18 = -1;
    title_screen_root->cycle_F4.flags_1C = 0xFF;
    title_screen_root->cycle_F4.flags_1C &= ~2;
    title_screen_root->cycle_F4.timer_06 = 0;
    title_screen_root->cycle_F4.mode_00 = 0;

    stepped_values_start_one(&title_screen_root->animation_128.slots[0], 60, 180, 0.0f, lbl_8034C640);
    stepped_values_start_one(&title_screen_root->animation_128.slots[1], 60, 300, 0.0f, lbl_8034C640);
    stepped_values_start_one(&title_screen_root->animation_128.slots[2], 60, 360, 0.0f, lbl_8034C640);
    stepped_values_start_one(&title_screen_root->animation_128.slots[3], 60, 300, 0.0f, lbl_8034C640);
    stepped_values_start_one(&title_screen_root->animation_128.slots[4], 60, 300, 0.0f, lbl_8034C640);

    camera_set_default_projection();
    title_screen_root->single_35C = model_load_with_textures("/title/ts900000.mld");
    texture_cache_register_list(title_screen_root->single_35C->owner_04->textures_20);
    sound_bank_load_and_wait("/sound/m5000000.mlt");
    handle = audio_stream_request_mode1(1, 0xAC44, 2, 0, 0, 0, "/sound/m02s.p16", 0x3C000);
    title_stream_handle = handle;
    if (handle != 0) {
        audio_stream_start_by_handle(handle);
    } else {
        title_music_failed = -1;
    }
    memory_card_clear_channel_flags();
    main_mode_states.mode_0C = 10;
}
