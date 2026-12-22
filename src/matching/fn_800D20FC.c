typedef int s32;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_803493C8;
extern u32 fog_off_color;

extern void fn_802517A8(s32 mode, void *color, f32 a, f32 b, f32 c, f32 d);
extern void render_forget_loaded_state(void);

void fog_turn_off_twin(void) {
    u32 color = fog_off_color;
    f32 value = lbl_803493C8;

    fn_802517A8(0, &color, value, value, value, value);
    render_forget_loaded_state();
}
