typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectQuadDrawFullscreenInput {
    f32 *positions;
    u8 *colors;
    s16 *rotations;
    s32 count;
} EffectQuadDrawFullscreenInput;

typedef struct EffectQuadDrawFullscreenEntry {
    f32 x_00;
    f32 y_04;
    u32 color_08;
} EffectQuadDrawFullscreenEntry;

typedef struct EffectQuadDrawFullscreenState {
    u8 pad_00[0x08];
    s16 index_08;
    u8 alpha_0A;
    u8 pad_0B;
    EffectQuadDrawFullscreenEntry entries_0C[4];
    s16 offset_x_3C;
    s16 offset_y_3E;
    void *texture_40;
} EffectQuadDrawFullscreenState;

extern const double lbl_80348D90;
extern const f32 lbl_80348D88;

extern s32 render_texture_select_list(void *texture);
extern void render_texture_bind_current_list(s32 index);
extern f32 screen_depth_map_range(f32 value);
extern void effect_draw_polygon_2d(EffectQuadDrawFullscreenInput *input, s32 count, s32 has_texture, void *texture,
                        s32 index, s32 flags, f32 value);

void effect_quad_draw_fullscreen(f32 depth, EffectQuadDrawFullscreenState *self, s32 triangle, s32 flags, s32 masked) {
    EffectQuadDrawFullscreenInput input;
    u8 colors[16];
    s16 rotations[8];
    f32 positions[8];
    EffectQuadDrawFullscreenInput *descriptor;
    s32 i;
    s16 texture_index;
    s32 count;
    s32 has_texture;
    u32 texture_count;

    descriptor = &input;
    descriptor->positions = positions;
    descriptor->colors = colors;
    descriptor->rotations = rotations;
    descriptor->count = 4;
    count = 4;
    descriptor->positions[0] = self->entries_0C[0].x_00;
    descriptor->positions[1] = self->entries_0C[0].y_04;
    descriptor->positions[2] = self->entries_0C[1].x_00;
    descriptor->positions[3] = self->entries_0C[1].y_04;
    descriptor->positions[4] = self->entries_0C[2].x_00;
    descriptor->positions[5] = self->entries_0C[2].y_04;
    descriptor->positions[6] = self->entries_0C[3].x_00;
    descriptor->positions[7] = self->entries_0C[3].y_04;
    if (triangle != 0) {
        descriptor->count = count = 3;
    }

    for (i = 0; i < 4; i++) {
        descriptor->positions[i * 2] = self->entries_0C[i].x_00;
        descriptor->positions[i * 2 + 1] = self->entries_0C[i].y_04;
        *(u32 *)&descriptor->colors[i * 4] = self->entries_0C[i].color_08;
        descriptor->colors[i * 4] =
            (u8)(lbl_80348D88 * (f32)(self->alpha_0A * descriptor->colors[i * 4]));
    }

    if (self->texture_40 != 0) {
        texture_index = self->index_08;
        texture_count = *(u32 *)((u8 *)self->texture_40 + 4);
        if (texture_count <= (u32)texture_index) {
            texture_index = (s16)(texture_count - 1);
        }
        render_texture_select_list(self->texture_40);
        render_texture_bind_current_list(texture_index);
        has_texture = 1;
        if (self->offset_x_3C < -256) {
            self->offset_x_3C = 255;
        }
        if (self->offset_x_3C > 255) {
            self->offset_x_3C = -256;
        }
        if (self->offset_y_3E < -256) {
            self->offset_y_3E = 255;
        }
        if (self->offset_y_3E > 255) {
            self->offset_y_3E = -256;
        }
        descriptor->rotations[0] = self->offset_x_3C + 1;
        descriptor->rotations[1] = 1 - self->offset_y_3E;
        descriptor->rotations[2] = self->offset_x_3C + 254;
        descriptor->rotations[3] = 1 - self->offset_y_3E;
        descriptor->rotations[4] = self->offset_x_3C + 254;
        descriptor->rotations[5] = 254 - self->offset_y_3E;
        descriptor->rotations[6] = self->offset_x_3C + 1;
        descriptor->rotations[7] = 254 - self->offset_y_3E;
    } else {
        has_texture = 0;
    }

    effect_draw_polygon_2d(descriptor, count, has_texture, self->texture_40, texture_index,
                (masked == 1) ? flags : 0, screen_depth_map_range(depth));
}
