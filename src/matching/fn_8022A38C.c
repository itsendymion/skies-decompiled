typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct TitleBootScreenWaitLoadModelOwner {
    u8 pad_00[0x20];
    void* model_20;
} TitleBootScreenWaitLoadModelOwner;

typedef struct TitleBootScreenWaitLoadResource {
    u8 pad_00[0x04];
    TitleBootScreenWaitLoadModelOwner* owner_04;
} TitleBootScreenWaitLoadResource;

typedef struct TitleBootScreenWaitLoadState {
    u8 pad_00[0x0C];
    s32 field_0C;
} TitleBootScreenWaitLoadState;

typedef struct TitleBootScreenWaitLoadTransform {
    u8 pad_00[0x14];
    f32 field_14;
} TitleBootScreenWaitLoadTransform;

extern f32 lbl_8034C640;
extern f32 lbl_8034C648;
extern f32 lbl_8034C690;
extern f32 lbl_8034C694;
extern f32 lbl_8034C698;
extern char boot_screen_quad[];
extern char title_boot_draw_context[];
extern TitleBootScreenWaitLoadState main_mode_states;
extern TitleBootScreenWaitLoadTransform title_boot_load_logo;
extern s32 title_fade_mode;
extern u32 title_fade_tick;
extern s32 title_aram_fill_state;
extern TitleBootScreenWaitLoadResource* boot_screen_model;

extern void draw_context_pop(char* arg0);
extern void draw_context_push(char* arg0);
extern void sprite_group_emit_to_ring_logo(TitleBootScreenWaitLoadTransform* arg0, s32 arg1, s32 arg2,
                        void* arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7,
                        f32 arg8, f32 arg9);
extern s32 title_front_fade_screen(s32* state, u32* counter, u32 limit);
extern s32 aram_cache_fill_step(s32* arg0);
extern void primitive_coloured_strip_2d(char* arg0, s32 arg1, s32 arg2);
extern void render_set_texture_filter(s32 arg0);

void title_boot_screen_wait_load(void) {
    TitleBootScreenWaitLoadTransform* transform;
    TitleBootScreenWaitLoadState* state;
    s32 ready;
    s32 zero;
    f32 value;

    primitive_coloured_strip_2d(boot_screen_quad, 4, 0);
    draw_context_push(title_boot_draw_context);
    render_set_texture_filter(0x2000);

    transform = &title_boot_load_logo;
    value = lbl_8034C640;
    transform->field_14 = lbl_8034C690;
    sprite_group_emit_to_ring_logo(transform, 0, 0, boot_screen_model->owner_04->model_20,
                lbl_8034C694, value, lbl_8034C698, lbl_8034C648, value,
                value);

    draw_context_pop(title_boot_draw_context);
    ready = aram_cache_fill_step(&title_aram_fill_state);

    if ((title_front_fade_screen(&title_fade_mode, &title_fade_tick, 0x96) != 0) &&
        (ready != 0)) {
        state = &main_mode_states;
        zero = 0;
        state->field_0C = 5;
        title_fade_mode = zero;
        title_fade_tick = zero;
    }
}
