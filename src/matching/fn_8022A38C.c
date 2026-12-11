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
extern char lbl_803165A0[];
extern TitleBootScreenWaitLoadState main_mode_states;
extern TitleBootScreenWaitLoadTransform lbl_802F9038;
extern s32 lbl_80347820;
extern u32 lbl_80347824;
extern s32 lbl_80347828;
extern TitleBootScreenWaitLoadResource* lbl_80347854;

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
    draw_context_push(lbl_803165A0);
    render_set_texture_filter(0x2000);

    transform = &lbl_802F9038;
    value = lbl_8034C640;
    transform->field_14 = lbl_8034C690;
    sprite_group_emit_to_ring_logo(transform, 0, 0, lbl_80347854->owner_04->model_20,
                lbl_8034C694, value, lbl_8034C698, lbl_8034C648, value,
                value);

    draw_context_pop(lbl_803165A0);
    ready = aram_cache_fill_step(&lbl_80347828);

    if ((title_front_fade_screen(&lbl_80347820, &lbl_80347824, 0x96) != 0) &&
        (ready != 0)) {
        state = &main_mode_states;
        zero = 0;
        state->field_0C = 5;
        lbl_80347820 = zero;
        lbl_80347824 = zero;
    }
}
