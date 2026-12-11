typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct EndingDrawTexturedQuadTexture {
    u8 pad_00[0xC];
    void **data;
} EndingDrawTexturedQuadTexture;

typedef struct EndingDrawTexturedQuadEntry {
    u32 unknown[2];
    EndingDrawTexturedQuadTexture *texture;
} EndingDrawTexturedQuadEntry;

typedef struct EndingDrawTexturedQuadTable {
    EndingDrawTexturedQuadEntry *entries;
} EndingDrawTexturedQuadTable;

typedef struct EndingDrawTexturedQuadSize {
    f32 width;
    f32 height;
} EndingDrawTexturedQuadSize;

typedef struct EndingDrawTexturedQuadVertex {
    f32 x, y, z, u, v;
    u32 color;
} EndingDrawTexturedQuadVertex;


extern void render_texture_select_list(EndingDrawTexturedQuadTable *table);
extern void render_texture_bind_by_key(void *data);
extern void primitive_textured_strip_2d(EndingDrawTexturedQuadVertex *vertices, u32 count, u32 flags);

void ending_draw_textured_quad(EndingDrawTexturedQuadTable *table, EndingDrawTexturedQuadSize *size, u32 color,
                 u16 index, u32 flags, f32 x, f32 y, f32 z) {
    EndingDrawTexturedQuadVertex out[4];
    EndingDrawTexturedQuadTexture *texture;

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
