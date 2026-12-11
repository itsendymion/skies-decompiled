typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectQuadDrawScrollingInput {
    f32 *positions;
    u8 *colors;
    s16 *rotations;
    s32 count;
} EffectQuadDrawScrollingInput;

typedef struct EffectQuadDrawScrollingState {
    f32 width_00;
    f32 height_04;
    s16 index_08;
    u16 mode_0A;
    s32 color_scale_0C;
    s32 color_mode_10;
    u8 color_14[4];
    s16 offset_x_18;
    s16 offset_y_1A;
    void *texture_1C;
} EffectQuadDrawScrollingState;

typedef struct EffectQuadDrawScrollingPair {
    s16 u;
    s16 v;
} EffectQuadDrawScrollingPair;
extern const f32 lbl_80348DCC;
extern const f32 lbl_80348D70;
extern const f32 lbl_80348D88;
extern const double lbl_80348D90;

extern s32 render_texture_select_list(void *texture);
extern void render_texture_bind_current_list(s32 index);
extern s32 render_matrix_push_copy(void *source);
extern s32 render_matrix_pop_several(s32 arg0);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(s32 matrix, u32 x, u32 y, void *z);
extern void battle_effect_quad_build(void *texture, s32 index, EffectQuadDrawScrollingInput *input,
                        s32 with_rotation, void *arg4);

static inline void fn_800A2D2C_swap(EffectQuadDrawScrollingInput *descriptor, s32 a, s32 b)
{
    EffectQuadDrawScrollingPair saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[a];

    ((EffectQuadDrawScrollingPair *)descriptor->rotations)[a] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[b];
    ((EffectQuadDrawScrollingPair *)descriptor->rotations)[b] = saved;
}

static inline void fn_800A2D2C_rotate(EffectQuadDrawScrollingInput *descriptor, s32 a, s32 b, s32 c, s32 d)
{
    EffectQuadDrawScrollingPair saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[a];

    ((EffectQuadDrawScrollingPair *)descriptor->rotations)[a] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[b];
    ((EffectQuadDrawScrollingPair *)descriptor->rotations)[b] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[c];
    ((EffectQuadDrawScrollingPair *)descriptor->rotations)[c] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[d];
    ((EffectQuadDrawScrollingPair *)descriptor->rotations)[d] = saved;
}

void effect_quad_draw_scrolling(EffectQuadDrawScrollingState *self, f32 *position, u32 *angles, void *arg3, void *arg4, u32 arg5, s32 arg6) {
    EffectQuadDrawScrollingInput input;
    EffectQuadDrawScrollingPair saved;
    f32 vertices[12];
    u8 colors[16];
    s16 rotations[8];
    s32 base;
    s32 i;
    EffectQuadDrawScrollingInput *descriptor;
    s16 texture_index;
    f32 depth;
    f32 neg_width;
    f32 neg_height;
    f32 half_width;
    f32 half_height;
    s32 count;
    u32 call_arg;

    descriptor = &input;
    descriptor->positions = vertices;
    descriptor->colors = colors;
    descriptor->rotations = rotations;
    descriptor->count = 4;

    if (self->offset_x_18 < -256) {
        self->offset_x_18 = 255;
    }
    if (self->offset_x_18 > 255) {
        self->offset_x_18 = -256;
    }
    if (self->offset_y_1A < -256) {
        self->offset_y_1A = 255;
    }
    if (self->offset_y_1A > 255) {
        self->offset_y_1A = -256;
    }

    half_width = lbl_80348DCC * self->width_00;
    half_height = lbl_80348DCC * self->height_04;
    depth = lbl_80348D70;
    neg_width = -half_width;
    neg_height = -half_height;

    descriptor->positions[0] = neg_width;
    descriptor->positions[1] = half_height;
    descriptor->positions[2] = depth;
    descriptor->rotations[0] = self->offset_x_18;
    descriptor->rotations[1] = -self->offset_y_1A;
    descriptor->positions[3] = half_width;
    descriptor->positions[4] = half_height;
    descriptor->positions[5] = depth;
    descriptor->rotations[2] = self->offset_x_18 + 255;
    descriptor->rotations[3] = -self->offset_y_1A;
    descriptor->positions[6] = half_width;
    descriptor->positions[7] = neg_height;
    descriptor->positions[8] = depth;
    descriptor->rotations[4] = self->offset_x_18 + 255;
    descriptor->rotations[5] = 255 - self->offset_y_1A;
    descriptor->positions[9] = neg_width;
    descriptor->positions[10] = neg_height;
    descriptor->positions[11] = depth;
    descriptor->rotations[6] = self->offset_x_18;
    descriptor->rotations[7] = 255 - self->offset_y_1A;

    if (self->mode_0A != 0) {
    switch (self->mode_0A) {
    case 1:
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1] = saved;
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2] = saved;
        break;
    case 2:
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3] = saved;
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2] = saved;
        break;
    case 3:
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1] = saved;
        break;
    case 4:
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2] = saved;
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3] = saved;
        break;
    case 5:
        saved = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[0] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[1] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[2] = ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3];
        ((EffectQuadDrawScrollingPair *)descriptor->rotations)[3] = saved;
        break;
    }
    }

    for (i = 0, base = 0; i < 4; base += 4, i++) {
        descriptor->colors[base] = self->color_14[0];
        if (self->color_mode_10 == 1) {
            descriptor->colors[base + 1] = self->color_14[1];
            descriptor->colors[base + 2] = self->color_14[2];
            descriptor->colors[base + 3] = self->color_14[3];
        } else {
            descriptor->colors[base + 3] = 0xff;
            descriptor->colors[base + 2] = 0xff;
            descriptor->colors[base + 1] = 0xff;
        }
        if (self->color_scale_0C == 1) {
            descriptor->colors[base + 1] =
                (u8)(lbl_80348D88 * (f32)(self->color_14[0] * descriptor->colors[base + 1]));
            descriptor->colors[base + 2] =
                (u8)(lbl_80348D88 * (f32)(self->color_14[0] * descriptor->colors[base + 2]));
            descriptor->colors[base + 3] =
                (u8)(lbl_80348D88 * (f32)(self->color_14[0] * descriptor->colors[base + 3]));
        }
    }

    if (self->texture_1C != 0) {
        texture_index = self->index_08;
        count = *(u32 *)((u8 *)self->texture_1C + 4);
        if (count <= (u32)texture_index) {
            texture_index = (s16)(count - 1);
        }
        render_texture_select_list(self->texture_1C);
        render_texture_bind_current_list(texture_index);
    }

    render_matrix_push_copy(0);
    render_matrix_translate(0, position[0], position[1], position[2]);
    render_matrix_rotate_yxz(0, angles[0], angles[1], arg3);

    call_arg = 0x00085000;
    if (arg6 == 1) {
        call_arg = arg5 | 0x00080000;
    }

    if (self->texture_1C != 0) {
        battle_effect_quad_build(self->texture_1C, texture_index, descriptor, 1, (void *)call_arg);
    } else {
        battle_effect_quad_build(self->texture_1C, texture_index, descriptor, 0, (void *)call_arg);
    }
    render_matrix_pop_several(1);
}
