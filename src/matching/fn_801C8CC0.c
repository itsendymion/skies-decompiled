typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801C8CC0Texture {
    u8 pad_00[0xC];
    void **data;
} Fn801C8CC0Texture;

typedef struct Fn801C8CC0Entry {
    u32 unknown[2];
    Fn801C8CC0Texture *texture;
} Fn801C8CC0Entry;

typedef struct Fn801C8CC0Table {
    Fn801C8CC0Entry *entries;
} Fn801C8CC0Table;

typedef struct Fn801C8CC0Size {
    f32 width;
    f32 height;
} Fn801C8CC0Size;

typedef struct Fn801C8CC0Vertex {
    f32 x, y, z, u, v;
    u32 color;
} Fn801C8CC0Vertex;


extern void render_texture_select_list(Fn801C8CC0Table *table);
extern void render_texture_bind_by_key(void *data);
extern void primitive_textured_strip_2d(Fn801C8CC0Vertex *vertices, u32 count, u32 flags);

void ending_draw_textured_quad(Fn801C8CC0Table *table, Fn801C8CC0Size *size, u32 color,
                 u16 index, u32 flags, f32 x, f32 y, f32 z) {
    Fn801C8CC0Vertex out[4];
    Fn801C8CC0Texture *texture;

    texture = table->entries[index].texture;
    render_texture_select_list(table);
    render_texture_bind_by_key(*texture->data);

    out[0].x = x;
    out[0].y = y;
    out[0].z = z;
    out[0].u = 0.0f;
    out[0].v = 0.0f;
    out[0].color = color;
    out[1].x = x;
    out[1].y = size->height + y;
    out[1].z = z;
    out[1].u = 0.0f;
    out[1].v = 1.0f;
    out[1].color = color;
    out[2].x = size->width + x;
    out[2].y = y;
    out[2].z = z;
    out[2].u = 1.0f;
    out[2].v = 0.0f;
    out[2].color = color;
    out[3].x = size->width + x;
    out[3].y = size->height + y;
    out[3].z = z;
    out[3].u = 1.0f;
    out[3].v = 1.0f;
    out[3].color = color;
    primitive_textured_strip_2d(out, 4, flags);
}
