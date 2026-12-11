typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectQuadDrawProjectedInput {
    f32 *positions;
    u8 *colors;
    s16 *rotations;
    s32 count;
} EffectQuadDrawProjectedInput;

typedef struct EffectQuadDrawProjectedGeometry {
    f32 *vertices;
    u8 *colors;
    s16 *rotations;
    s32 count;
} EffectQuadDrawProjectedGeometry;

typedef struct EffectQuadDrawProjectedState {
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
} EffectQuadDrawProjectedState;

extern const double lbl_80348D78;
extern const f32 lbl_80348D88;

extern s32 render_texture_select_list(void *texture);
extern void render_texture_bind_current_list(s32 index);
extern void viewport_unproject_point(f32 x, f32 y, f32 z, f32 *out);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 matrix);
extern void effect_draw_strip_or_loop(EffectQuadDrawProjectedGeometry *geometry, s32 count, u32 mode, s32 flags, void *texture,
                        s32 index);
extern void render_matrix_pop(void);

void effect_quad_draw_projected(f32 depth, EffectQuadDrawProjectedState *self, f32 *positions, s32 flags)
{
    EffectQuadDrawProjectedInput input;
    u8 colors[16];
    s16 rotations[8];
    f32 vertices[12];
    EffectQuadDrawProjectedGeometry geometry;
    EffectQuadDrawProjectedInput *descriptor;
    s32 base;
    u8 color;
    f32 scale;
    s16 *rotation_table;
    s32 i;
    s16 texture_index;
    f32 *position;
    f32 *vertex;
    u32 mode;

    descriptor = &input;
    descriptor->positions = positions;
    descriptor->colors = colors;
    descriptor->rotations = rotations;
    descriptor->count = 4;
    texture_index = 0;

    for (i = 0, base = 0; i < 4; base += 4, i++) {
        if (i == 0 || i == 3) {
            color = self->color_a_1c[0];
        } else {
            color = self->color_b_20[0];
        }
        if (self->mode_12 == 1 && (i == 0 || i == 1)) {
            color = 0;
        }
        input.colors[base] = color;

        if (self->color_mode_18 != 0) {
            if (i == 0 || i == 3) {
                input.colors[base + 1] = self->color_a_1c[1];
                input.colors[base + 2] = self->color_a_1c[2];
                input.colors[base + 3] = self->color_a_1c[3];
            } else {
                input.colors[base + 1] = self->color_b_20[1];
                input.colors[base + 2] = self->color_b_20[2];
                input.colors[base + 3] = self->color_b_20[3];
            }
        } else {
            input.colors[base + 3] = 0xff;
            input.colors[base + 2] = 0xff;
            input.colors[base + 1] = 0xff;
        }

        if (self->color_scale_14 != 0) {
            scale = lbl_80348D88 * (f32)color;
            input.colors[base + 1] = (u8)(scale * (f32)input.colors[base + 1]);
            input.colors[base + 2] = (u8)(scale * (f32)input.colors[base + 2]);
            input.colors[base + 3] = (u8)(scale * (f32)input.colors[base + 3]);
        }
    }

    if (self->texture_28 != 0) {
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
        texture_index = self->index_08;
        if (*(u32 *)((u8 *)self->texture_28 + 4) <= (u32)texture_index) {
            texture_index = 0;
        }
        render_texture_select_list(self->texture_28);
        render_texture_bind_current_list(texture_index);
        mode = 0x80000060;
    } else {
        mode = 0x60;
    }

    geometry.vertices = vertices;
    geometry.colors = colors;
    if (mode & 0x80000000) {
        rotation_table = rotations;
    } else {
        rotation_table = 0;
    }
    geometry.rotations = rotation_table;
    geometry.count = 4;

    for (i = 0; i < 4; i++) {
        viewport_unproject_point(positions[i * 2], positions[i * 2 + 1], depth, &vertices[i * 3]);
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    effect_draw_strip_or_loop(&geometry, 4, mode, flags, self->texture_28, texture_index);
    render_matrix_pop();
}
