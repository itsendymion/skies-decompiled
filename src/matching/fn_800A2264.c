typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectQuadDrawWorldInput {
    f32 *positions;
    u8 *colors;
    s16 *rotations;
    s32 count;
} EffectQuadDrawWorldInput;

typedef struct EffectQuadDrawWorldState {
    u8 pad_00[0x08];
    s16 index_08;
    s16 x_0A;
    s16 y_0C;
    s16 z_0E;
    s16 w_10;
    u16 mode_12;
    s32 color_scale_14;
    s32 color_mode_18;
    u8 color_a_1c[4];
    u8 color_b_20[4];
    s16 offset_x_24;
    s16 offset_y_26;
    void *texture_28;
} EffectQuadDrawWorldState;

extern const double lbl_80348D78;
extern const f32 lbl_80348D88;

extern s32 render_texture_select_list(void *texture);
extern void render_texture_bind_current_list(s32 index);
extern void battle_effect_quad_build(void *texture, s32 index, EffectQuadDrawWorldInput *input,
                        s32 with_rotation, void *arg4);

void effect_quad_draw_world(EffectQuadDrawWorldState *self, void *positions, u32 arg2, s32 arg3) {
    EffectQuadDrawWorldInput input;
    EffectQuadDrawWorldInput *descriptor;
    u8 colors[16];
    s16 rotations[8];
    s32 base;
    s32 i;
    s16 texture_index;
    u8 color;
    s32 count;
    f32 scale;
    u32 call_arg;

    descriptor = &input;
    descriptor->positions = positions;
    descriptor->colors = colors;
    descriptor->rotations = rotations;
    descriptor->count = 4;

    for (i = 0, base = 0; i < 4; base += 4, i++) {

        if (i == 0 || i == 3) {
            color = self->color_a_1c[0];
        } else {
            color = self->color_b_20[0];
        }
        if (self->mode_12 == 1 && (i == 0 || i == 1)) {
            color = 0;
        }
        descriptor->colors[base] = color;

        if (self->color_mode_18 == 1) {
            if (i == 0 || i == 3) {
                descriptor->colors[base + 1] = self->color_a_1c[1];
                descriptor->colors[base + 2] = self->color_a_1c[2];
                descriptor->colors[base + 3] = self->color_a_1c[3];
            } else {
                descriptor->colors[base + 1] = self->color_b_20[1];
                descriptor->colors[base + 2] = self->color_b_20[2];
                descriptor->colors[base + 3] = self->color_b_20[3];
            }
        } else {
            descriptor->colors[base + 3] = 0xff;
            descriptor->colors[base + 2] = 0xff;
            descriptor->colors[base + 1] = 0xff;
        }

        if (self->color_scale_14 == 1) {
            scale = lbl_80348D88 * (f32)color;
            descriptor->colors[base + 1] =
                (u8)((f32)descriptor->colors[base + 1] * scale);
            descriptor->colors[base + 2] =
                (u8)((f32)descriptor->colors[base + 2] * scale);
            descriptor->colors[base + 3] =
                (u8)((f32)descriptor->colors[base + 3] * scale);
        }
    }

    if (self->texture_28 != 0) {
        texture_index = self->index_08;
        count = *(u32 *)((u8 *)self->texture_28 + 4);

        if (count <= (u32)texture_index) {
            texture_index = (s16)(count - 1);
        }
        render_texture_select_list(self->texture_28);
        render_texture_bind_current_list(texture_index);
        if (self->offset_x_24 < -256) {
            self->offset_x_24 = 255;
        }
        if (self->offset_x_24 > 255) {
            self->offset_x_24 = -256;
        }
        if (self->offset_y_26 < -256) {
            self->offset_y_26 = 255;
        }
        if (self->offset_y_26 > 255) {
            self->offset_y_26 = -256;
        }
        descriptor->rotations[0] = self->x_0A + self->offset_x_24;
        descriptor->rotations[1] = self->z_0E - self->offset_y_26;
        descriptor->rotations[2] = self->y_0C + self->offset_x_24;
        descriptor->rotations[3] = self->z_0E - self->offset_y_26;
        descriptor->rotations[4] = self->y_0C + self->offset_x_24;
        descriptor->rotations[5] = self->w_10 - self->offset_y_26;
        descriptor->rotations[6] = self->x_0A + self->offset_x_24;
        descriptor->rotations[7] = self->w_10 - self->offset_y_26;
    }

    call_arg = 0x00084000;
    if (arg3 == 1) {
        call_arg = arg2 | 0x00080000;
    }

    if (self->texture_28 != 0) {
        battle_effect_quad_build(self->texture_28, texture_index, descriptor, 1,
                    (void *)call_arg);
    } else {
        battle_effect_quad_build(self->texture_28, texture_index, descriptor, 0,
                    (void *)call_arg);
    }
}
