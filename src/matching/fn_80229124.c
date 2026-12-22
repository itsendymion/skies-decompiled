typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleMovieStateFadeListSlot {
    u32 flags_00;
    u8 pad_04[0x30];
    f32 value_34;
    u8 pad_38[0x18];
} TitleMovieStateFadeListSlot;

typedef struct TitleMovieStateFadeListResource {
    u8 pad_00[0x20];
    void *field_20;
} TitleMovieStateFadeListResource;

typedef struct TitleMovieStateFadeListHolder {
    u8 pad_00[4];
    TitleMovieStateFadeListResource *resource_04;
} TitleMovieStateFadeListHolder;

typedef struct TitleMovieStateFadeListRoot {
    u8 pad_000[0x18];
    u8 state_18;
    u8 pad_019[0x10F];
    TitleMovieStateFadeListSlot slots_128[5];
    u8 pad_2B8[0xA4];
    TitleMovieStateFadeListHolder *holder_35C;
} TitleMovieStateFadeListRoot;

typedef struct TitleMovieStateFadeListController {
    u8 pad_00[8];
    u32 flags_08;
} TitleMovieStateFadeListController;

typedef struct TitleMovieStateFadeListList {
    u8 pad_00[0x1C];
} TitleMovieStateFadeListList;

typedef struct TitleMovieStateFadeListScreen {
    u8 pad_000[0x138];
    TitleMovieStateFadeListList list_138;
    u8 pad_154[0xD4];
    TitleMovieStateFadeListList list_228;
    u8 pad_244[0x2B4];
    TitleMovieStateFadeListList list_4F8;
} TitleMovieStateFadeListScreen;

typedef struct TitleMovieStateFadeListScene {
    u8 pad_00[0x0C];
    u32 mode_0C;
} TitleMovieStateFadeListScene;

extern u32 __OSBusClock : 0x800000F8;
#define OS_TIMER_CLOCK (__OSBusClock / 4)

extern TitleMovieStateFadeListRoot *title_screen_root;
extern TitleMovieStateFadeListController *pad_record_table[];
extern TitleMovieStateFadeListScreen title_sprite_data;
extern TitleMovieStateFadeListScene main_mode_states;
extern u32 title_stream_milliseconds;
extern u32 title_stream_handle;
extern s32 title_fade_mode;
extern s32 title_fade_tick;
extern s32 title_start_sound_handle;
extern u32 title_stream_start_tick;
extern s32 title_music_failed;
extern const char title_music_path[];
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C644;
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C64C;
extern const f32 lbl_8034C650;
extern const f32 lbl_8034C654;

extern void title_draw_cycle_scene(void);
extern void stepped_values_advance_four(TitleMovieStateFadeListSlot *slot);
extern void sprite_group_emit_to_ring_logo(void *list, f32, f32, f32, f32, u32, u32, f32, f32, void *);
extern void title_start_fade_list(void);
extern s32 sound_handle_is_playing(u32 handle);
extern void fade_clear_now(void);
extern void fade_start_to_black(f32 value);
extern void task_run_scheduler_pass(void);
extern void sound_handle_stop_fading(u32 handle, s32 mode);
extern void title_menu_make_task(void);
extern s32 sound_effect_play(s32 first, s32 second, s32 third);
extern u32 OSGetTick(void);
extern u32 audio_stream_request_mode1(u32 mode, u32 rate, u32 channels, u32 arg3, u32 arg4, u32 arg5,
                       const char *path, u32 size);
extern void audio_stream_start_by_handle(u32 handle);

static inline s32 fn_80229124_stream_active(void)
{
    if (title_stream_milliseconds > 0x1686B) {
        return sound_handle_is_playing(title_stream_handle);
    }
    return 1;
}

static inline void update_items(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        stepped_values_advance_four(&title_screen_root->slots_128[i]);
    }
}

static inline void draw_panels(void)
{
    TitleMovieStateFadeListScreen *screen = &title_sprite_data;
    TitleMovieStateFadeListSlot *slots;

    title_draw_cycle_scene();
    slots = title_screen_root->slots_128;
    update_items();
    sprite_group_emit_to_ring_logo(&screen->list_138, lbl_8034C640, lbl_8034C640, lbl_8034C644, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[0].value_34,
                title_screen_root->holder_35C->resource_04->field_20);
    sprite_group_emit_to_ring_logo(&screen->list_228, lbl_8034C640, lbl_8034C640, lbl_8034C64C, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[4].value_34,
                title_screen_root->holder_35C->resource_04->field_20);
    sprite_group_emit_to_ring_logo(&screen->list_4F8, lbl_8034C640, lbl_8034C640, lbl_8034C650, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[4].value_34,
                title_screen_root->holder_35C->resource_04->field_20);
}

void title_movie_state_fade_list(void)
{
    u32 elapsed;
    u32 handle;

    draw_panels();
    title_start_fade_list();

    if (fn_80229124_stream_active() == 0) {
        main_mode_states.mode_0C = 0xD;
        fade_clear_now();
        fade_start_to_black(lbl_8034C654);
        title_fade_mode = 3;
        title_fade_tick = 0;
        task_run_scheduler_pass();
        if (fn_80229124_stream_active() != 0) {
            sound_handle_stop_fading(title_stream_handle, 0x1A);
        }
        title_screen_root->state_18 = 0x77;
    } else if (pad_record_table[0]->flags_08 & 0x1000) {
        main_mode_states.mode_0C = 0xC;
        title_menu_make_task();
        title_start_sound_handle = sound_effect_play(0xE, 5, 1);
    }

    elapsed = (OSGetTick() - title_stream_start_tick) / (OS_TIMER_CLOCK / 1000);
    title_stream_milliseconds = elapsed;
    if (elapsed < 0x1686B && elapsed > 1000 && sound_handle_is_playing(title_stream_handle) == 0) {
        title_stream_start_tick = OSGetTick();
        title_stream_milliseconds = 0;
        handle = audio_stream_request_mode1(1, 0xAC44, 2, 0, 0, 0, title_music_path, 0x3C000);
        title_stream_handle = handle;
        if (handle != 0) {
            audio_stream_start_by_handle(handle);
        } else {
            title_music_failed = -1;
        }
    }
    task_run_scheduler_pass();

}
