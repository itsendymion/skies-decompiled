typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct EffectQuadDrawInputResource {
    u8 pad_00[4];
    u32 count_04;
} EffectQuadDrawInputResource;

typedef struct EffectQuadDrawInputInput {
    f32 width_00;
    f32 height_04;
    s16 index_08;
    u8 pad_0a[2];
    s32 color_scale_0c;
    s32 color_type_10;
    u8 color_14[4];
    u8 pad_18[4];
    EffectQuadDrawInputResource *resource_1c;
} EffectQuadDrawInputInput;

typedef union EffectQuadDrawInputColor {
    u8 bytes[4];
    u32 word;
} EffectQuadDrawInputColor;

typedef struct EffectQuadDrawInputRecord {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 color;
} EffectQuadDrawInputRecord;

extern const f32 lbl_80348DCC;
extern const f32 lbl_80348D80;
extern const f32 lbl_80348D70;
extern const f32 lbl_80348D74;
extern const f32 lbl_80348D88;
extern const double lbl_80348D78;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(void *arg0);
extern void render_matrix_current_rotate_euler(void *arg0, s32 arg1);
extern s32 render_texture_select_list(void *resource);
extern void render_texture_bind_current_list(s32 index);
extern void effect_draw_textured_strip(void *resource, s32 index,
                        EffectQuadDrawInputRecord *records, s32 count,
                        s32 flag, void *arg5);
extern void render_matrix_pop(void);

void effect_quad_draw_input(EffectQuadDrawInputInput *input, void *arg1, void *arg2, void *arg3) {
    f32 x;
    f32 y;
    u8 first_color;
    EffectQuadDrawInputColor color;
    EffectQuadDrawInputRecord records[4];

    x = lbl_80348DCC * input->width_00;
    y = lbl_80348DCC * input->height_04;
    first_color = input->color_14[0];
    color.bytes[0] = first_color;
    if (input->color_type_10 != 0) {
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
        s16 index = input->index_08;
        if (input->resource_1c->count_04 <= index) {
            index = input->resource_1c->count_04 - 1;
        }
        render_texture_select_list(input->resource_1c);
        render_texture_bind_current_list(index);

        {
            f32 tex_coord = lbl_80348D74;
            f32 base_coord = lbl_80348D70;

            records[3].x = x;
            records[2].x = x;
            x *= lbl_80348D80;
            records[2].y = y;
            records[0].y = y;
            y *= lbl_80348D80;
            records[2].t = base_coord;
            records[0].t = base_coord;
            records[1].s = base_coord;
            records[0].s = base_coord;
            records[3].t = tex_coord;
            records[1].t = tex_coord;
            records[3].s = tex_coord;
            records[2].s = tex_coord;
            records[1].z = base_coord;
            records[3].z = base_coord;
            records[2].z = base_coord;
            records[0].z = base_coord;
            records[1].x = x;
            records[0].x = x;
            records[1].y = y;
            records[3].y = y;
            records[3].color = color.word;
            records[2].color = color.word;
            records[1].color = color.word;
            records[0].color = color.word;
        }
        effect_draw_textured_strip(input->resource_1c, index, records, 4, 1, arg3);
    }
    render_matrix_pop();
}
