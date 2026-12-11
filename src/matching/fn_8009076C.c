typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct EffectQuadDrawPosition {
    f32 x;
    f32 y;
    f32 z;
} EffectQuadDrawPosition;

/* The 4-vertex quad object initialised by effect_quad_init. */
typedef struct EffectQuadDrawRender {
    void *texture_00;
    u8 pad_04[0x50];
    EffectQuadDrawPosition *positions_54;
    u32 *colors_58;
    s16 *coords_5C;
    s32 count_60;
    f32 translate_x_64;
    f32 translate_y_68;
    f32 translate_z_6C;
    u32 value_70;
    u32 value_74;
    u32 value_78;
    f32 scale_x_7C;
    f32 scale_y_80;
    f32 scale_z_84;
} EffectQuadDrawRender;

typedef struct EffectQuadDrawVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 color;
} EffectQuadDrawVertex;

extern const f32 lbl_80348B4C;

extern void render_texture_select_list(void *texture);
extern s32 render_texture_bind_current_list(s32 index);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void camera_face_matrix_all(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_rotate_zyx(s32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void primitive_textured_strip_3d(void *vertices, s32 count, s32 matrix_id);
extern void render_matrix_pop(void);

/* Builds four vertices in the order 0, 3, 1, 2 from the render's positions,
   s16 texture coordinates (scaled by 1/255) and packed colours, binds the
   texture, sets up the draw, applies the translation, either
   camera_face_matrix_all(0, 0, 0, 0) (mode 0) or render_matrix_rotate_zyx with the render's two
   words, and the scale, then
   draws the four vertices. */
void effect_quad_draw(s32 mode, EffectQuadDrawRender *render)
{
    u32 order[4] = {0, 3, 1, 2};
    EffectQuadDrawVertex vertices[4];
    s32 i;
    EffectQuadDrawVertex *vertex;

    vertex = vertices;
    for (i = 0; i < 4; i++) {
        u32 index = order[i];

        vertex->x = render->positions_54[index].x;
        vertex->y = render->positions_54[index].y;
        vertex->z = render->positions_54[index].z;
        vertex->s = lbl_80348B4C * render->coords_5C[index * 2];
        vertex->t = lbl_80348B4C * render->coords_5C[index * 2 + 1];
        vertex->color = render->colors_58[index];
        vertex++;
    }
    render_texture_select_list(render->texture_00);
    render_texture_bind_current_list(0);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, render->translate_x_64, render->translate_y_68, render->translate_z_6C);
    if (mode == 0) {
        camera_face_matrix_all(0, 0, 0, 0);
    } else {
        render_matrix_rotate_zyx(0, render->value_74, render->value_74, render->value_78);
    }
    render_matrix_scale(0, render->scale_x_7C, render->scale_y_80, render->scale_z_84);
    primitive_textured_strip_3d(vertices, 4, 1);
    render_matrix_pop();
}
