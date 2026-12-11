typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct EffectQuadDrawOffsetResource {
    u8 pad_00[4];
    u32 count_04;
} EffectQuadDrawOffsetResource;

typedef struct EffectQuadDrawOffsetInput {
    f32 width_00;
    f32 height_04;
    s16 index_08;
    u16 mode_0a;
    s32 color_scale_0c;
    s32 color_type_10;
    u8 color_14[4];
    s16 offset_x_18;
    s16 offset_y_1a;
    EffectQuadDrawOffsetResource *resource_1c;
} EffectQuadDrawOffsetInput;

typedef union EffectQuadDrawOffsetColor {
    u8 bytes[4];
    u32 word;
} EffectQuadDrawOffsetColor;

typedef struct EffectQuadDrawOffsetVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} EffectQuadDrawOffsetVertex;

typedef struct EffectQuadDrawOffsetRecord {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 color;
} EffectQuadDrawOffsetRecord;

extern const f32 lbl_80348DCC;
extern const f32 lbl_80348D70;
extern const f32 lbl_80348D74;
extern const f32 lbl_80348D88;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(void *arg0);
extern void render_matrix_current_rotate_euler(void *arg0, s32 arg1);
extern s32 render_texture_select_list(void *resource);
extern void render_texture_bind_current_list(s32 index);
extern void render_set_depth_test(s32 enabled, s32 mode, s32 update);
extern void primitive_textured_strip_3d(EffectQuadDrawOffsetRecord *records, s32 count, s32 matrix_id);
extern void primitive_coloured_strip_3d(EffectQuadDrawOffsetVertex *vertices, s32 count, s32 matrix_id);
extern void render_matrix_pop(void);

void effect_quad_draw_offset(EffectQuadDrawOffsetInput *input, void *arg1, void *arg2)
{
    f32 x;
    f32 y;
    u8 first_color;
    EffectQuadDrawOffsetColor color;
    EffectQuadDrawOffsetVertex vertices[4];
    EffectQuadDrawOffsetRecord records[4];
    s16 index;
    f32 saved;

    x = lbl_80348DCC * input->width_00;
    y = lbl_80348DCC * input->height_04;
    first_color = input->color_14[0];
    color.bytes[0] = first_color;
    if (input->color_type_10 == 1) {
        color.bytes[1] = input->color_14[1];
        color.bytes[2] = input->color_14[2];
        color.bytes[3] = input->color_14[3];
    } else {
        color.bytes[3] = 0xff;
        color.bytes[2] = 0xff;
        color.bytes[1] = 0xff;
    }

    if (input->color_scale_0c != 0) {
        f32 scale = lbl_80348D88 * (f32)first_color;
        color.bytes[1] = (u8)((f32)color.bytes[1] * scale);
        color.bytes[2] = (u8)((f32)color.bytes[2] * scale);
        color.bytes[3] = (u8)((f32)color.bytes[3] * scale);
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_current_translate(arg1);
    render_matrix_current_rotate_euler(arg2, 1);

    if (input->resource_1c != 0) {
        index = input->index_08;
        if (input->resource_1c->count_04 <= index) {
            index = input->resource_1c->count_04 - 1;
        }
        render_texture_select_list(input->resource_1c);
        render_texture_bind_current_list(index);

        if (input->offset_x_18 == 0 && input->offset_y_1a == 0) {
            f32 base_coord = lbl_80348D70;

            records[2].t = base_coord;
            records[0].t = base_coord;
            records[1].s = base_coord;
            records[0].s = base_coord;
            records[3].t = lbl_80348D74;
            records[1].t = lbl_80348D74;
            records[3].s = lbl_80348D74;
            records[2].s = lbl_80348D74;
        } else {
            f32 one;
            f32 u;
            f32 v;

            if (input->offset_x_18 < -256) {
                input->offset_x_18 = 255;
            } else if (input->offset_x_18 > 255) {
                input->offset_x_18 = -256;
            }
            if (input->offset_y_1a < -256) {
                input->offset_y_1a = 255;
            } else if (input->offset_y_1a > 255) {
                input->offset_y_1a = -256;
            }
            one = 1.0f;
            u = lbl_80348D88 * (f32)input->offset_x_18;
            v = lbl_80348D88 * (f32)-input->offset_y_1a;
            records[1].s = u;
            records[0].s = u;
            records[3].s = one + u;
            records[2].s = records[3].s;
            records[2].t = v;
            records[0].t = v;
            records[3].t = one + v;
            records[1].t = records[3].t;
        }

        if (input->mode_0a != 0) {
        switch (input->mode_0a) {
        case 1:
            saved = records[0].s;
            records[0].s = records[2].s;
            records[2].s = saved;
            saved = records[3].s;
            records[3].s = records[1].s;
            records[1].s = saved;
            break;
        case 2:
            saved = records[0].t;
            records[0].t = records[1].t;
            records[1].t = saved;
            saved = records[3].t;
            records[3].t = records[2].t;
            records[2].t = saved;
            break;
        case 3:
        {
            f32 saved_t;
            f32 saved_s;

            saved_s = records[0].s;
            saved_t = records[0].t;
            records[0].s = records[1].s;
            records[1].s = records[3].s;
            records[3].s = records[2].s;
            records[2].s = saved_s;
            records[0].t = records[1].t;
            records[1].t = records[3].t;
            records[3].t = records[2].t;
            records[2].t = saved_t;
            break;
        }
        case 4:
            saved = records[0].s;
            records[0].s = records[3].s;
            records[3].s = saved;
            saved = records[1].s;
            records[1].s = records[2].s;
            records[2].s = saved;
            saved = records[0].t;
            records[0].t = records[3].t;
            records[3].t = saved;
            saved = records[1].t;
            records[1].t = records[2].t;
            records[2].t = saved;
            break;
        case 5:
        {
            f32 saved_t;
            f32 saved_s;

            saved_s = records[0].s;
            saved_t = records[0].t;
            records[0].s = records[2].s;
            records[2].s = records[3].s;
            records[3].s = records[1].s;
            records[1].s = saved_s;
            records[0].t = records[2].t;
            records[2].t = records[3].t;
            records[3].t = records[1].t;
            records[1].t = saved_t;
            break;
        }
        }
        }

        {
            f32 neg_y;
            f32 neg_x;
            f32 base;

            neg_x = -x;
            base = lbl_80348D70;
            neg_y = -y;
            records[1].z = base;
            records[3].z = base;
            records[2].z = base;
            records[0].z = base;
            records[1].x = neg_x;
            records[0].x = neg_x;
            records[2].y = y;
            records[0].y = y;
            records[3].x = x;
            records[2].x = x;
            records[1].y = neg_y;
            records[3].y = neg_y;
        }
        records[3].color = color.word;
        records[2].color = color.word;
        records[1].color = color.word;
        records[0].color = color.word;
        render_set_depth_test(0, 3, 0);
        primitive_textured_strip_3d(records, 4, 1);
        render_set_depth_test(1, 3, 1);
    } else {
        {
            f32 neg_y;
            f32 neg_x;
            f32 base;

            neg_x = -x;
            base = lbl_80348D70;
            neg_y = -y;
            vertices[1].z = base;
            vertices[3].z = base;
            vertices[2].z = base;
            vertices[0].z = base;
            vertices[1].x = neg_x;
            vertices[0].x = neg_x;
            vertices[2].y = y;
            vertices[0].y = y;
            vertices[3].x = x;
            vertices[2].x = x;
            vertices[1].y = neg_y;
            vertices[3].y = neg_y;
        }
        vertices[3].color = color.word;
        vertices[2].color = color.word;
        vertices[1].color = color.word;
        vertices[0].color = color.word;
        render_set_depth_test(0, 3, 0);
        primitive_coloured_strip_3d(vertices, 4, 1);
        render_set_depth_test(1, 3, 1);
    }
    render_matrix_pop();
}
