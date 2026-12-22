typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleMovieStateRestartMusicSlot {
    u32 flags_00;
    u8 pad_04[0x30];
    f32 value_34;
    u8 pad_38[0x18];
} TitleMovieStateRestartMusicSlot;

typedef struct TitleMovieStateRestartMusicResource {
    u8 pad_00[0x20];
    void *field_20;
} TitleMovieStateRestartMusicResource;

typedef struct TitleMovieStateRestartMusicHolder {
    u8 pad_00[4];
    TitleMovieStateRestartMusicResource *resource_04;
} TitleMovieStateRestartMusicHolder;

typedef struct TitleMovieStateRestartMusicRoot {
    u8 pad_000[0x18];
    u8 pad_018[0x110];
    TitleMovieStateRestartMusicSlot slots_128[5];
    u8 pad_2B8[0xA4];
    TitleMovieStateRestartMusicHolder *holder_35C;
} TitleMovieStateRestartMusicRoot;

typedef struct TitleMovieStateRestartMusicList {
    u8 pad_00[0x1C];
} TitleMovieStateRestartMusicList;

typedef struct TitleMovieStateRestartMusicScreen {
    u8 pad_000[0x138];
    TitleMovieStateRestartMusicList list_138;
    u8 pad_154[0xD4];
    TitleMovieStateRestartMusicList list_228;
    u8 pad_244[0x2B4];
    TitleMovieStateRestartMusicList list_4F8;
} TitleMovieStateRestartMusicScreen;

typedef struct TitleMovieStateRestartMusicScene {
    u8 pad_00[0x0C];
    u32 mode_0C;
} TitleMovieStateRestartMusicScene;

extern u32 __OSBusClock : 0x800000F8;
#define OS_TIMER_CLOCK (__OSBusClock / 4)

extern TitleMovieStateRestartMusicRoot *title_screen_root;
extern TitleMovieStateRestartMusicScreen title_sprite_data;
extern TitleMovieStateRestartMusicScene main_mode_states;
extern u32 title_stream_milliseconds;
extern u32 title_stream_handle;
extern u32 title_stream_start_tick;
extern s32 title_music_failed;
extern const char title_music_path[];
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C644;
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C64C;
extern const f32 lbl_8034C650;

extern void title_draw_cycle_scene(void);
extern void stepped_values_advance_four(TitleMovieStateRestartMusicSlot *slot);
extern void sprite_group_emit_to_ring_logo(void *list, f32, f32, f32, f32, u32, u32, f32, f32, void *);
extern s32 title_start_fade_list(void);
extern s32 sound_handle_is_playing(u32 handle);
extern void task_run_scheduler_pass(void);
extern u32 OSGetTick(void);
extern u32 audio_stream_request_mode1(u32 mode, u32 rate, u32 channels, u32 arg3, u32 arg4, u32 arg5,
                       const char *path, u32 size);
extern void audio_stream_start_by_handle(u32 handle);

static inline void update_items(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        stepped_values_advance_four(&title_screen_root->slots_128[i]);
    }
}

static inline void draw_panels(void)
{
    TitleMovieStateRestartMusicScreen *screen = &title_sprite_data;
    TitleMovieStateRestartMusicSlot *slots;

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

void title_movie_state_restart_music(void)
{
    u32 elapsed;
    u32 handle;

    draw_panels();
    if (title_start_fade_list() != 0) {
        main_mode_states.mode_0C = 0xB;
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
