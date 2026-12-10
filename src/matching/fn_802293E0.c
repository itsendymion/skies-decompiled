typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn802293E0Slot {
    u32 flags_00;
    u8 pad_04[0x30];
    f32 value_34;
    u8 pad_38[0x18];
} Fn802293E0Slot;

typedef struct Fn802293E0Resource {
    u8 pad_00[0x20];
    void *field_20;
} Fn802293E0Resource;

typedef struct Fn802293E0Holder {
    u8 pad_00[4];
    Fn802293E0Resource *resource_04;
} Fn802293E0Holder;

typedef struct Fn802293E0Root {
    u8 pad_000[0x18];
    u8 pad_018[0x110];
    Fn802293E0Slot slots_128[5];
    u8 pad_2B8[0xA4];
    Fn802293E0Holder *holder_35C;
} Fn802293E0Root;

typedef struct Fn802293E0List {
    u8 pad_00[0x1C];
} Fn802293E0List;

typedef struct Fn802293E0Screen {
    u8 pad_000[0x138];
    Fn802293E0List list_138;
    u8 pad_154[0xD4];
    Fn802293E0List list_228;
    u8 pad_244[0x2B4];
    Fn802293E0List list_4F8;
} Fn802293E0Screen;

typedef struct Fn802293E0Scene {
    u8 pad_00[0x0C];
    u32 mode_0C;
} Fn802293E0Scene;

extern u32 __OSBusClock : 0x800000F8;
#define OS_TIMER_CLOCK (__OSBusClock / 4)

extern Fn802293E0Root *lbl_8034784C;
extern Fn802293E0Screen title_sprite_data;
extern Fn802293E0Scene main_mode_states;
extern u32 lbl_80347840;
extern u32 title_stream_handle;
extern u32 title_stream_start_tick;
extern s32 lbl_8034783C;
extern const char lbl_802D96D8[];
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C644;
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C64C;
extern const f32 lbl_8034C650;

extern void title_draw_cycle_scene(void);
extern void stepped_values_advance_four(Fn802293E0Slot *slot);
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
        stepped_values_advance_four(&lbl_8034784C->slots_128[i]);
    }
}

static inline void draw_panels(void)
{
    Fn802293E0Screen *screen = &title_sprite_data;
    Fn802293E0Slot *slots;

    title_draw_cycle_scene();
    slots = lbl_8034784C->slots_128;
    update_items();
    sprite_group_emit_to_ring_logo(&screen->list_138, lbl_8034C640, lbl_8034C640, lbl_8034C644, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[0].value_34,
                lbl_8034784C->holder_35C->resource_04->field_20);
    sprite_group_emit_to_ring_logo(&screen->list_228, lbl_8034C640, lbl_8034C640, lbl_8034C64C, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[4].value_34,
                lbl_8034784C->holder_35C->resource_04->field_20);
    sprite_group_emit_to_ring_logo(&screen->list_4F8, lbl_8034C640, lbl_8034C640, lbl_8034C650, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[4].value_34,
                lbl_8034784C->holder_35C->resource_04->field_20);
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
    lbl_80347840 = elapsed;
    if (elapsed < 0x1686B && elapsed > 1000 && sound_handle_is_playing(title_stream_handle) == 0) {
        title_stream_start_tick = OSGetTick();
        lbl_80347840 = 0;
        handle = audio_stream_request_mode1(1, 0xAC44, 2, 0, 0, 0, lbl_802D96D8, 0x3C000);
        title_stream_handle = handle;
        if (handle != 0) {
            audio_stream_start_by_handle(handle);
        } else {
            lbl_8034783C = -1;
        }
    }
    task_run_scheduler_pass();
}
