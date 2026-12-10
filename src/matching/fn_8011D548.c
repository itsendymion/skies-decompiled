typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8011D548Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn8011D548Vec3;

typedef struct Fn8011D548Vertex {
    Fn8011D548Vec3 position;
    u8 pad_0C[8];
    u32 color_14;
} Fn8011D548Vertex;

typedef struct Fn8011D548Entry {
    Fn8011D548Vertex vertices[4];
    void *source_60;
} Fn8011D548Entry;

typedef struct Fn8011D548Short {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Fn8011D548Short;

extern Fn8011D548Entry *streak_quads;
extern s32 streak_quad_count;
extern Fn8011D548Short field_quad_vertices[4];
extern u8 field_quad_sort_swap[];

extern void viewport_unproject_point(f32 x, f32 y, f32 z, Fn8011D548Vec3 *out);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void render_set_blend_side(s32 index, s32 value);
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 matrix);
extern void render_texture_bind_by_key(void *resource);
extern void primitive_textured_strip_3d(void *entries, s32 count, s32 mode);
extern void primitive_coloured_strip_3d(void *buffer, s32 count, s32 mode);
extern void render_matrix_pop(void);

void field_quads_sort_and_draw(void)
{
    s32 i;
    s32 j;
    Fn8011D548Entry *entry;
    Fn8011D548Entry *second;
    Fn8011D548Vec3 out;

    if (streak_quad_count == 0 || streak_quads == 0) {
        return;
    }
    entry = streak_quads;
    for (i = 0; i < streak_quad_count; i++) {
        for (j = 0; j < 4; j++) {
            viewport_unproject_point(entry->vertices[j].position.x, entry->vertices[j].position.y, entry->vertices[j].position.z, &out);
            entry->vertices[j].position.x = out.x;
            entry->vertices[j].position.y = out.y;
            entry->vertices[j].position.z = out.z;
        }
        entry++;
    }
    if (streak_quad_count >= 2) {
        for (i = 0; i < streak_quad_count - 1; i++) {
            for (j = streak_quad_count - 1; j >= i + 1; j--) {
                if (i != j) {
                    entry = &streak_quads[i];
                    second = &streak_quads[j];

                    if (entry->vertices[0].position.z > second->vertices[0].position.z) {
                        memcpy(field_quad_sort_swap, entry, sizeof(Fn8011D548Entry));
                        memcpy(entry, second, sizeof(Fn8011D548Entry));
                        memcpy(second, field_quad_sort_swap, sizeof(Fn8011D548Entry));
                    }
                }
            }
        }
    }
    render_set_blend_side(0, 8);
    render_set_blend_side(1, 6);
    render_set_depth_test(0, 7, 1);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    entry = streak_quads;
    for (i = 0; i < streak_quad_count; i++) {
        if (entry->source_60 != 0) {
            render_texture_bind_by_key(entry->source_60);
            primitive_textured_strip_3d(entry, 4, 1);
        } else {
            for (j = 0; j < 4; j++) {
                field_quad_vertices[j].x = entry->vertices[j].position.x;
                field_quad_vertices[j].y = entry->vertices[j].position.y;
                field_quad_vertices[j].z = entry->vertices[j].position.z;
                field_quad_vertices[j].color = entry->vertices[j].color_14;
            }
            primitive_coloured_strip_3d(field_quad_vertices, 4, 1);
        }
        entry++;
    }
    render_matrix_pop();
    render_set_depth_test(1, 3, 1);
    streak_quad_count = 0;
}
