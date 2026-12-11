typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RadialRingBlendColourState {
    u32 flags;
    u8 pad_04[0x74];
    u8 color[4];
} RadialRingBlendColourState;

extern const f32 lbl_80348E70;
extern const f32 lbl_80348E9C;

u32 radial_ring_blend_colour(RadialRingBlendColourState *state, f32 amount, u32 color, int preserve_alpha) {
    u8 *input = (u8 *)&color;
    u8 output[4];
    f32 base_a;
    f32 base_r;
    f32 base_g;
    f32 base_b;
    f32 inverse = lbl_80348E70 - amount;

    if (state->flags & 0x200) {
        base_a = (f32)state->color[0] * amount;
        base_r = (f32)state->color[1] * amount;
        base_g = (f32)state->color[2] * amount;
        base_b = (f32)state->color[3] * amount;
    } else {
        base_b = lbl_80348E9C * amount;
        base_g = base_b;
        base_r = base_b;
        base_a = base_b;
    }

    output[3] = (u8)((f32)input[3] * inverse + base_b);
    output[2] = (u8)((f32)input[2] * inverse + base_g);
    output[1] = (u8)((f32)input[1] * inverse + base_r);
    if (preserve_alpha != 0) {
        output[0] = input[0];
    } else {
        output[0] = (u8)((f32)input[0] * inverse + base_a);
    }

    return *(u32 *)output;
}
