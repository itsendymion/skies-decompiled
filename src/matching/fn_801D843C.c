typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Context {
    u32 words[10];
} Context;

typedef struct SourceRecord {
    u32 resource_index;
    f32 y;
    f32 z;
    f32 scale;
    f32 w;
} SourceRecord;

typedef struct Entry {
    u32 source_index;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u32 color;
    u8 rest[0x1C];
} Entry;

typedef struct SourceTable {
    SourceRecord *records;
    Entry *entries;
    u32 count;
    u8 pad_0C[8];
    f32 base_x;
    f32 base_y;
} SourceTable;

typedef struct Resource {
    u8 pad_00[0x0C];
    void *object;
} Resource;

typedef struct ResourceObject {
    void *inner;
} ResourceObject;

typedef struct ResourceTable {
    void **entries;
} ResourceTable;

typedef struct RenderVertex {
    f32 x;
    f32 y;
    f32 depth;
    f32 u;
    f32 v;
    u32 color;
} RenderVertex;

typedef struct RenderPacket {
    RenderVertex vertices[4];
} RenderPacket;

extern const f32 lbl_8034BE18;
extern const f32 lbl_8034BE28;
extern const f32 lbl_8034BE38;
extern const f32 lbl_8034BE3C;
extern const f32 lbl_8034BE40;
extern RenderPacket sprite_texture_list_quad;

extern s32 sprite_group_can_draw(SourceTable *);
extern void draw_context_init_default(Context *context);
extern s32 draw_context_push(Context *context);
extern void draw_context_pop(s32 mode);
extern void draw_context_reapply_full(void);
extern void packed_colour_scale_bytes(u32 color, void *bytes, f32 alpha, f32 scale);
extern f32 screen_depth_map_range(f32 depth);
extern void render_texture_select_list(void *resource);
extern void render_texture_bind_by_key(void *resource);
extern void primitive_textured_strip_2d(RenderPacket *packet, s32 count, u32);

#pragma fp_contract on
void sprite_group_draw_with_texture_list(SourceTable *table, u32 flags, s32 mode, s32 draw_flags,
                 u32 alternate, ResourceTable *resources, f32 depth,
                 f32 unused, f32 left, f32 right)
{
    u32 original_color;
    s32 i;
    RenderPacket *packet;
    SourceRecord *source;
    Entry *entries;
    u32 color;
    Context context;
    void *resource;
    f32 offset;
    f32 add_x;
    f32 add_y;
    f32 depth_value;
    u8 color_bytes[4];

    if (sprite_group_can_draw(table) == 0) {
        return;
    }

    draw_context_init_default(&context);
    context.words[2] |= flags;
    switch (mode) {
    case 1: context.words[7]=8; context.words[8]=10; break;
    case 2: context.words[7]=3; context.words[8]=8; break;
    case 3: context.words[7]=3; context.words[8]=4; break;
    }
    draw_context_push(&context);

    if (depth > lbl_8034BE28) {
        depth = lbl_8034BE28;
    }
    if (left < 0.0f) {
        left = 0.0f;
    }
    if (right < 0.0f) {
        right = 0.0f;
    }
    if (lbl_8034BE18 < right) {
        right = lbl_8034BE18;
    }

    if (resources == 0) {
        draw_context_pop(0);
        draw_context_reapply_full();
        return;
    }

    render_texture_select_list(resources);
    packet = &sprite_texture_list_quad;
    for (i = 0; (u32)i < table->count; i++) {
        if (alternate == 0) {
            add_x = 0.0f;
            add_y = lbl_8034BE18;
        } else {
            add_x = lbl_8034BE3C;
            add_y = lbl_8034BE40;
        }

        offset = lbl_8034BE38 * (f32)i + depth;
        entries = &table->entries[i];
        source = &table->records[entries->source_index];
        resource = resources->entries[source->resource_index * 3 + 2];
        if (resource == 0) {
            draw_context_pop(0);
            draw_context_reapply_full();
            return;
        }
        if (*(void **)((u8 *)resource + 0x0C) == 0) {
            draw_context_pop(0);
            draw_context_reapply_full();
            return;
        }

        original_color = entries->color;
        packed_colour_scale_bytes(original_color, color_bytes, left, right);
        color = ((u32)color_bytes[0] << 24) + ((u32)color_bytes[1] << 16) +
                ((u32)color_bytes[2] << 8) + color_bytes[3];
        entries->color = color;
        packet->vertices[0].x = table->base_x + entries->x + add_x;
        packet->vertices[0].y = table->base_y + entries->y;
        packet->vertices[0].u = source->y;
        packet->vertices[0].v = source->z;
        packet->vertices[1].x = packet->vertices[0].x;
        packet->vertices[1].y = table->base_y + entries->w;
        packet->vertices[1].u = packet->vertices[0].u;
        packet->vertices[1].v = source->w;
        packet->vertices[2].x = add_y * (table->base_x + entries->z);
        packet->vertices[2].y = packet->vertices[0].y;
        packet->vertices[2].u = source->scale;
        packet->vertices[2].v = packet->vertices[0].v;
        packet->vertices[3].x = packet->vertices[2].x;
        packet->vertices[3].y = packet->vertices[1].y;
        packet->vertices[3].u = packet->vertices[2].u;
        packet->vertices[3].v = packet->vertices[1].v;
        depth_value = screen_depth_map_range(offset);
        packet->vertices[0].x = packet->vertices[0].x * add_y + add_x;
        packet->vertices[0].depth = depth_value;
        packet->vertices[0].color = entries->color;
        packet->vertices[1].x = packet->vertices[1].x * add_y + add_x;
        packet->vertices[1].depth = depth_value;
        packet->vertices[1].color = entries->color;
        packet->vertices[2].x = packet->vertices[2].x * add_y + add_x;
        packet->vertices[2].depth = depth_value;
        packet->vertices[2].color = entries->color;
        packet->vertices[3].x = packet->vertices[3].x * add_y + add_x;
        packet->vertices[3].depth = depth_value;
        packet->vertices[3].color = entries->color;
        resource = resources->entries[source->resource_index * 3 + 2];
        render_texture_bind_by_key(((ResourceObject *)((Resource *)resource)->object)->inner);
        primitive_textured_strip_2d(packet, 4, draw_flags);
        entries->color = original_color;
    }

    draw_context_pop(0);
    draw_context_reapply_full();
}
#pragma fp_contract reset
