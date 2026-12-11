typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowDrawBackdropState {
    u16 flags;
    u8 pad_02[0x0A];
    u32 color;
    u8 pad_10[2];
    s16 field_12;
} MessageWindowDrawBackdropState;

extern const f32 lbl_80349C88;
extern const f32 lbl_80349C8C;
extern const f32 lbl_80349CA0;
extern const f32 lbl_80349CE0;
extern const f32 lbl_80349CE4;
extern const f32 lbl_80349CE8;
extern const f32 lbl_80349CEC;
extern const f32 lbl_80349CF0;
extern void render_set_blend_side(int arg0, int arg1);
extern void message_window_draw_filled_rect(f32 x, f32 y, f32 width, f32 height, f32 depth, u32 color);
extern void message_window_draw_fading_rect(f32 x, f32 y, f32 width, f32 height, f32 depth, u32 color);

void message_window_draw_backdrop(MessageWindowDrawBackdropState *state, f32 alpha) {
    u32 color;
    u8 *color_bytes;
    f32 y;

    color = state->color;
    color_bytes = (u8 *)&color;
    if (lbl_80349C8C > alpha) {
        if (lbl_80349C88 < alpha) {
            color_bytes[0] = color_bytes[0] * alpha;
        } else {
            return;
        }
    }

    render_set_blend_side(0, 8);
    render_set_blend_side(1, 6);

    if ((state->flags & 0x800) != 0) {
        message_window_draw_filled_rect(lbl_80349C88, lbl_80349C88, lbl_80349CE0,
                    lbl_80349CE4, lbl_80349CE8, color);
    } else {
        y = (f32)state->field_12 - lbl_80349CA0;
        message_window_draw_filled_rect(lbl_80349C88, y, lbl_80349CE0, lbl_80349CEC,
                    lbl_80349CE8, color);
        y -= lbl_80349CF0;
        message_window_draw_fading_rect(lbl_80349C88, y, lbl_80349CE0, lbl_80349CF0,
                    lbl_80349CE8, color);
    }
}
