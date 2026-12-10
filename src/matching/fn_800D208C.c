typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Color {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} Color;

extern const f32 lbl_803493CC;
extern f32 fog_far;
extern f32 fog_near;

extern void fn_802517A8(int mode, Color *color,
                       f32 first, f32 second, f32 third, f32 fourth);
extern void render_forget_loaded_state(void);

void fog_set_linear(u32 packed_color, f32 scale) {
    Color temporary;
    Color color;

    temporary.red = packed_color >> 8;
    temporary.green = packed_color >> 16;
    temporary.blue = packed_color >> 24;
    temporary.alpha = 0xFF;
    color = temporary;

    fn_802517A8(2, &color, lbl_803493CC * scale,
                -fog_far, -fog_near, -fog_far);
    render_forget_loaded_state();
}
