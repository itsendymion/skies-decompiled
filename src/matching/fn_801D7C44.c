typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SpriteDrawTexturedQuadVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} SpriteDrawTexturedQuadVertex;

typedef struct SpriteDrawTexturedQuadTexture {
    void *data_00;
    u8 pad_04[0x0C];
    u32 width_10;
    u32 height_14;
} SpriteDrawTexturedQuadTexture;

typedef struct SpriteDrawTexturedQuadEntry {
    u8 pad_00[0x0C];
    SpriteDrawTexturedQuadTexture *texture_0C;
} SpriteDrawTexturedQuadEntry;

typedef struct SpriteDrawTexturedQuadHeader {
    u8 pad_00[8];
    SpriteDrawTexturedQuadEntry *entries_08;
} SpriteDrawTexturedQuadHeader;

typedef struct SpriteDrawTexturedQuadResource {
    SpriteDrawTexturedQuadHeader *header_00;
} SpriteDrawTexturedQuadResource;

typedef struct SpriteDrawTexturedQuadSprite {
    u16 enabled_00;
    u8 pad_02[6];
    f32 depth_08;
    u8 pad_0C[4];
    u32 flags_10;
    u32 special_14;
    f32 rgb_18;
    f32 alpha_1C;
    u32 mode_20;
    u32 colors_24[4];
    f32 texture_x_34;
    f32 texture_y_38;
    f32 width_3C;
    f32 height_40;
    f32 x_44;
    f32 y_48;
} SpriteDrawTexturedQuadSprite;

extern const f32 lbl_8034BE18;

extern void draw_context_init_default(u32 *record);
extern s32 draw_context_push(u32 *record);
extern void render_texture_select_list(SpriteDrawTexturedQuadResource *resource);
extern void render_texture_bind_by_key(void *data);
extern void packed_colour_scale_bytes(u32 color, u8 *bytes, f32 rgb, f32 alpha);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_textured_strip_2d(SpriteDrawTexturedQuadVertex *vertices, u32 count, u32 mode);
extern void draw_context_pop(s32 mode);
extern void draw_context_reapply_full(void);

static inline u32 fn_801D7C44_pack(const u8 *bytes)
{
    return ((u32)bytes[0] << 24) + ((u32)bytes[1] << 16) + ((u32)bytes[2] << 8) + bytes[3];
}

static inline SpriteDrawTexturedQuadTexture *fn_801D7C44_texture(SpriteDrawTexturedQuadResource *resource)
{
    return resource->header_00->entries_08->texture_0C;
}

void sprite_draw_textured_quad(SpriteDrawTexturedQuadResource *resource, SpriteDrawTexturedQuadSprite *sprite)
{
    u8 bytes[4];
    u32 record[10];
    SpriteDrawTexturedQuadVertex vertices[4];
    SpriteDrawTexturedQuadTexture *texture;
    u32 color0;
    u32 color1;
    u32 color2;
    u32 color3;
    f32 depth;
    u32 value;
    f32 z;
    f32 scale_u;
    f32 scale_v;

    if (resource == 0) {
        return;
    }
    if (sprite->enabled_00 == 0) {
        return;
    }
    draw_context_init_default(record);
    record[2] |= sprite->flags_10;
    if (sprite->special_14 != 0) {
        record[7] = 8;
        record[8] = 0xA;
    }
    draw_context_push(record);
    render_texture_select_list(resource);
    texture = fn_801D7C44_texture(resource);
    render_texture_bind_by_key(texture->data_00);
    depth = sprite->depth_08;
    value = sprite->colors_24[0];
    packed_colour_scale_bytes(value, bytes, sprite->rgb_18, sprite->alpha_1C);
    color0 = fn_801D7C44_pack(bytes);
    value = sprite->colors_24[1];
    packed_colour_scale_bytes(value, bytes, sprite->rgb_18, sprite->alpha_1C);
    color1 = fn_801D7C44_pack(bytes);
    value = sprite->colors_24[2];
    packed_colour_scale_bytes(value, bytes, sprite->rgb_18, sprite->alpha_1C);
    color2 = fn_801D7C44_pack(bytes);
    value = sprite->colors_24[3];
    packed_colour_scale_bytes(value, bytes, sprite->rgb_18, sprite->alpha_1C);
    color3 = fn_801D7C44_pack(bytes);
    z = screen_depth_map_range(depth);
    value = texture->width_10;
    scale_u = lbl_8034BE18 / (f32)value;
    value = texture->height_14;
    scale_v = lbl_8034BE18 / (f32)value;
    vertices[0].x = sprite->x_44;
    vertices[0].y = sprite->y_48;
    vertices[0].z = z;
    vertices[0].u = scale_u * sprite->texture_x_34;
    vertices[0].v = scale_v * sprite->texture_y_38;
    vertices[0].color = color0;
    vertices[2].x = sprite->x_44 + sprite->width_3C;
    vertices[2].y = sprite->y_48;
    vertices[2].z = z;
    vertices[2].u = scale_u * (sprite->texture_x_34 + sprite->width_3C);
    vertices[2].v = scale_v * sprite->texture_y_38;
    vertices[2].color = color2;
    vertices[3].x = sprite->x_44 + sprite->width_3C;
    vertices[3].y = sprite->y_48 + sprite->height_40;
    vertices[3].z = z;
    vertices[3].u = scale_u * (sprite->texture_x_34 + sprite->width_3C);
    vertices[3].v = scale_v * (sprite->texture_y_38 + sprite->height_40);
    vertices[3].color = color3;
    vertices[1].x = sprite->x_44;
    vertices[1].y = sprite->y_48 + sprite->height_40;
    vertices[1].z = z;
    vertices[1].u = scale_u * sprite->texture_x_34;
    vertices[1].v = scale_v * (sprite->texture_y_38 + sprite->height_40);
    vertices[1].color = color1;
    primitive_textured_strip_2d(vertices, 4, sprite->mode_20);
    draw_context_pop(0);
    draw_context_reapply_full();
}
