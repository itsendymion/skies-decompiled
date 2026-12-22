typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleMovieStateAdvanceOrLeaveSlot {
    u32 flags_00;
    u8 pad_04[0x30];
    f32 value_34;
    u8 pad_38[0x18];
} TitleMovieStateAdvanceOrLeaveSlot;

typedef struct TitleMovieStateAdvanceOrLeaveHolder {
    u8 pad_00[0x20];
    void *resource_20;
} TitleMovieStateAdvanceOrLeaveHolder;

typedef struct TitleMovieStateAdvanceOrLeaveOwner {
    u8 pad_00[4];
    TitleMovieStateAdvanceOrLeaveHolder *holder_04;
} TitleMovieStateAdvanceOrLeaveOwner;

typedef struct TitleMovieStateAdvanceOrLeaveMainState {
    u8 pad_000[0x18];
    s8 kind_18;
    u8 pad_019[0x10F];
    TitleMovieStateAdvanceOrLeaveSlot slots_128[5];
    u8 pad_2B8[0xA4];
    TitleMovieStateAdvanceOrLeaveOwner *owner_35C;
} TitleMovieStateAdvanceOrLeaveMainState;

typedef struct TitleMovieStateAdvanceOrLeaveGlobal {
    u8 pad_00[0x0C];
    s32 mode_0C;
} TitleMovieStateAdvanceOrLeaveGlobal;

extern u8 title_sprite_data[];
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C644;
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C64C;
extern const f32 lbl_8034C650;
extern TitleMovieStateAdvanceOrLeaveMainState *title_screen_root;
extern TitleMovieStateAdvanceOrLeaveGlobal main_mode_states;
extern s32 title_fade_mode;
extern u32 title_fade_tick;
extern void *title_stream_handle;

extern void title_draw_cycle_scene(void);
extern void stepped_values_advance_four(TitleMovieStateAdvanceOrLeaveSlot *slot);
extern void sprite_group_emit_to_ring_logo(void *text, f32 value0, f32 value1, f32 value2, f32 value3, s32 arg1,
                        u32 arg2, f32 value4, f32 value5, void *resource);
extern s32 title_front_fade_screen(s32 *state, u32 *counter, u32 limit);
extern void sound_request_stop_by_id(void *resource);
extern void title_screen_teardown(void);
extern void controller_store_flag_word(s32 value);

static inline void update_items(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        stepped_values_advance_four(&title_screen_root->slots_128[i]);
    }
}

static inline void draw_panels(void)
{
    u8 *table = title_sprite_data;
    TitleMovieStateAdvanceOrLeaveSlot *slots;

    title_draw_cycle_scene();
    slots = title_screen_root->slots_128;
    update_items();
    sprite_group_emit_to_ring_logo(table + 0x138, lbl_8034C640, lbl_8034C640, lbl_8034C644, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[0].value_34, title_screen_root->owner_35C->holder_04->resource_20);
    sprite_group_emit_to_ring_logo(table + 0x228, lbl_8034C640, lbl_8034C640, lbl_8034C64C, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[4].value_34, title_screen_root->owner_35C->holder_04->resource_20);
    sprite_group_emit_to_ring_logo(table + 0x4F8, lbl_8034C640, lbl_8034C640, lbl_8034C650, lbl_8034C648, 0, 0,
                lbl_8034C640, slots[4].value_34, title_screen_root->owner_35C->holder_04->resource_20);
}

void title_movie_state_advance_or_leave(void)
{

    draw_panels();
    if (title_front_fade_screen(&title_fade_mode, &title_fade_tick, 0) != 0) {
        sound_request_stop_by_id(title_stream_handle);
        title_screen_teardown();
        switch (title_screen_root->kind_18) {
        case 'w':
            main_mode_states.mode_0C = 2;
            break;
        case 0:
        default:
            controller_store_flag_word(1);
            main_mode_states.mode_0C = 0xE;
            break;
        case 1:
            controller_store_flag_word(1);
            main_mode_states.mode_0C = 0x10;
            break;
        }
    }
}
