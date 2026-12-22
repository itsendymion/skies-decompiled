typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleMovieStateRunMenuResource {
    u8 pad_00[0x20];
    void *field_20;
} TitleMovieStateRunMenuResource;

typedef struct TitleMovieStateRunMenuHolder {
    u8 pad_00[4];
    TitleMovieStateRunMenuResource *resource;
} TitleMovieStateRunMenuHolder;

typedef struct TitleMovieStateRunMenuSlot {
    u8 pad_00[0x34];
    f32 value_34;
    u8 pad_38[0x18];
} TitleMovieStateRunMenuSlot;

typedef struct TitleMovieStateRunMenuRoot {
    u8 pad_00[0x18];
    s8 result_18;
    u8 pad_19[0xF3];
    u32 field_10C;
    u8 pad_110[0x18];
    TitleMovieStateRunMenuSlot slots_128[5];
    u8 pad_2B8[0xA4];
    TitleMovieStateRunMenuHolder *holder;
} TitleMovieStateRunMenuRoot;

typedef struct TitleMovieStateRunMenuState {
    u8 pad_00[0x0C];
    s32 state_0C;
} TitleMovieStateRunMenuState;

extern u8 title_sprite_data[];
extern u8 title_music_path[];
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C644;
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C64C;
extern const f32 lbl_8034C650;
extern const f32 lbl_8034C654;
extern TitleMovieStateRunMenuRoot *title_screen_root;
extern TitleMovieStateRunMenuState main_mode_states;
extern void *title_stream_handle;
extern u32 title_start_sound_handle;
extern s32 title_music_failed;
extern u32 title_stream_milliseconds;
extern u32 title_stream_start_tick;
extern s32 title_fade_mode;
extern u32 title_fade_tick;

extern u32 OSGetTick(void);
extern void fade_start_to_black(f32 value);
extern void fade_clear_now(void);
extern void sprite_group_emit_to_ring_logo(void *list, f32 x, f32 y, f32 width, f32 height,
                        s32 flags, s32 mode, f32 depth, f32 alpha, void *model);
extern void title_menu_request_end(void);
extern s32 title_menu_choice(void);
extern void stepped_values_advance_four(TitleMovieStateRunMenuSlot *slot);
extern void *audio_stream_request_mode1(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                         u32 arg5, u32 arg6, u32 arg7);
extern void audio_stream_start_by_handle(u32 object);
extern s32 sound_handle_is_playing(void *object);
extern void sound_handle_stop_fading(u32 object, s32 mode);
extern void task_run_scheduler_pass(void);
extern void title_draw_cycle_scene(void);

static inline void update_items(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        stepped_values_advance_four(&title_screen_root->slots_128[i]);
    }
}

static inline void draw_panels(void) {
    u8 *base;
    TitleMovieStateRunMenuSlot *slots;

    base = title_sprite_data;
    title_draw_cycle_scene();
    slots = title_screen_root->slots_128;
    update_items();

    sprite_group_emit_to_ring_logo(base + 0x138, lbl_8034C640, lbl_8034C640, lbl_8034C644, lbl_8034C648,
                0, 0, lbl_8034C640, slots[0].value_34,
                title_screen_root->holder->resource->field_20);
    sprite_group_emit_to_ring_logo(base + 0x228, lbl_8034C640, lbl_8034C640, lbl_8034C64C, lbl_8034C648,
                0, 0, lbl_8034C640, slots[4].value_34,
                title_screen_root->holder->resource->field_20);
    sprite_group_emit_to_ring_logo(base + 0x4F8, lbl_8034C640, lbl_8034C640, lbl_8034C650, lbl_8034C648,
                0, 0, lbl_8034C640, slots[4].value_34,
                title_screen_root->holder->resource->field_20);

}

void title_movie_state_run_menu(void) {
    s32 ready;
    u32 now;
    u32 bus_clock;
    s8 result;

    draw_panels();
    task_run_scheduler_pass();
    ready = (title_stream_milliseconds > 0x1686B) ? sound_handle_is_playing(title_stream_handle) : 1;
    if (ready == 0) {
        main_mode_states.state_0C = 0xD;
        fade_clear_now();
        fade_start_to_black(lbl_8034C654);
        title_fade_mode = 3;
        title_fade_tick = 0;
        task_run_scheduler_pass();

        ready = (title_stream_milliseconds > 0x1686B) ? sound_handle_is_playing(title_stream_handle) : 1;
        if (ready != 0) {
            sound_handle_stop_fading((u32)title_stream_handle, 0x1A);
        }
        title_menu_request_end();
        task_run_scheduler_pass();
        task_run_scheduler_pass();
        task_run_scheduler_pass();
        title_screen_root->result_18 = 0x77;
        return;
    }

    now = OSGetTick();
    bus_clock = (*(u32 *)0x800000F8 >> 2) / 1000;
    title_stream_milliseconds = (now - title_stream_start_tick) / bus_clock;
    if (title_stream_milliseconds < 0x1686B && title_stream_milliseconds > 1000) {
        if (sound_handle_is_playing(title_stream_handle) == 0) {
            title_stream_start_tick = OSGetTick();
            title_stream_milliseconds = 0;
            title_stream_handle = audio_stream_request_mode1(1, 0xAC44, 2, 0, 0, 0,
                                       (u32)title_music_path, 0x3C000);
            if (title_stream_handle != 0) {
                audio_stream_start_by_handle((u32)title_stream_handle);
            } else {
                title_music_failed = -1;
            }
        }
    }

    result = (s8)title_menu_choice();
    title_screen_root->result_18 = result;
    if (result >= 0) {
        main_mode_states.state_0C = 0xD;
        fade_clear_now();
        fade_start_to_black(lbl_8034C654);
        title_fade_mode = 3;
        title_fade_tick = 0;
        task_run_scheduler_pass();

        ready = (title_stream_milliseconds > 0x1686B) ? sound_handle_is_playing(title_stream_handle) : 1;
        if (ready != 0) {
            sound_handle_stop_fading((u32)title_stream_handle, 0x1A);
        }
    } else if (title_screen_root->result_18 == -2) {
        title_screen_root->field_10C = 0;
    }
}
