typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef struct Source {
    u32 texture;
    f32 u0, v0, u1, v1;
} Source;
typedef struct Model {
    u32 source;
    f32 x0, y0, x1, y1;
    u32 color;
    u8 rest[0x1c];
} Model;
typedef struct List {
    Source *sources;
    Model *models;
    u32 count;
} List;
typedef struct Texture {
    u8 pad[0xc];
    void **data;
} Texture;
typedef struct TextureEntry {
    u32 unknown[2];
    Texture *texture;
} TextureEntry;
typedef struct Resource {
    TextureEntry *entries;
} Resource;
extern u8 menu_sprite_output[];
extern const f32 lbl_8034BBD4;
extern int render_texture_select_list(void *);
extern int render_texture_bind_by_key(void *);
extern void packed_colour_scale_bytes(u32, u8 *, f32, f32);
extern void menu_sprite_quad_fill(void *, f32, f32, f32, Source *, Model *, u32);
extern void primitive_textured_strip_2d(void *, u32, u32);
int menu_sprites_draw_models_at(List *list, Resource *resource, u32 flags, f32 x, f32 y, f32 z, f32 rgb,
                f32 alpha) {
    u8 bytes[4];
    u32 color;
    u32 old_color;
    int i;
    u8 *output;
    Source *source;
    Model *model;
    if (list != 0) {
        render_texture_select_list(resource);
        output = menu_sprite_output;
        for (i = 0; (u32)i < list->count; i++) {
            model = &list->models[i];
            old_color = model->color;
            source = &list->sources[model->source];
            packed_colour_scale_bytes(old_color, bytes, rgb, alpha);
            color = ((u32)bytes[0] << 24) + ((u32)bytes[1] << 16) + ((u32)bytes[2] << 8) + bytes[3];
            menu_sprite_quad_fill(output, x, y, z + lbl_8034BBD4 * (f32)i, source, model, color);
            render_texture_bind_by_key(*resource->entries[source->texture].texture->data);
            primitive_textured_strip_2d(output, 4, flags & 1);
            model->color = old_color;
        }
        return list->count;
    }
    return (int)list;
}
