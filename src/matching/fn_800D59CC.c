typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct OverlayActorDrawQuadAllocation {
    f32 *positions;
    u32 *colors;
    s16 *texcoords;
    s32 count;
} OverlayActorDrawQuadAllocation;

typedef struct OverlayActorDrawQuadEntry {
    u32 resource;
    f32 depth;
} OverlayActorDrawQuadEntry;

typedef struct OverlayActorDrawQuadTable {
    u16 flags;
    u16 pad_02;
} OverlayActorDrawQuadTable;

typedef struct OverlayActorDrawQuadState {
    u8 pad_00[0x1c];
    f32 channels[4];
    u8 pad_2c[0x15c];
    u32 flags_188;
    u8 pad_18c[0x74];
    s16 index_200;
    u8 pad_202[0x3a];
    u32 resource_23c;
    u8 pad_240[0x20];
    OverlayActorDrawQuadTable *table_260;
    u8 pad_264[4];
    OverlayActorDrawQuadAllocation *allocation_268;
} OverlayActorDrawQuadState;

typedef struct OverlayActorDrawQuadTexturedVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} OverlayActorDrawQuadTexturedVertex;

typedef struct OverlayActorDrawQuadFlatVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} OverlayActorDrawQuadFlatVertex;

extern const f32 lbl_803494CC;
extern const f32 lbl_803494D0;
extern const f32 lbl_803494C8;
extern s32 overlay_quad_corner_indices[4];
extern OverlayActorDrawQuadFlatVertex coloured_strip_vertices[4];
extern OverlayActorDrawQuadTexturedVertex sprite_vertices[4];

extern void render_texture_bind_by_key(void *resource);
extern f32 screen_depth_map_range(f32 depth);
extern void draw_context_copy_current(void *context);
extern int draw_context_push(void *context);
extern void render_set_texture_filter(s32 value);
extern void primitive_textured_strip_2d(void *vertices, s32 count, s32 mode);
extern void primitive_coloured_strip_2d(void *vertices, s32 count, s32 mode);
extern int draw_context_pop(void *destination);

void overlay_actor_draw_quad(OverlayActorDrawQuadState *state) {
    OverlayActorDrawQuadAllocation *allocation;
    u8 indices[4];
    s32 index_words[4];
    u32 color;
    f32 depth;
    s32 mode;
    s32 textured;
    s32 i;

    index_words[0] = overlay_quad_corner_indices[0];
    index_words[1] = overlay_quad_corner_indices[1];
    index_words[2] = overlay_quad_corner_indices[2];
    index_words[3] = overlay_quad_corner_indices[3];

    if (lbl_803494C8 >= state->channels[0]) {
        return;
    }

    allocation = state->allocation_268;

    if ((state->flags_188 & 1) != 0) {
        OverlayActorDrawQuadEntry *entry;
        if (state->resource_23c == 0xFFFFFFFF) return;
        entry = (OverlayActorDrawQuadEntry *)(state->table_260 + 1);
        entry += state->index_200;
        render_texture_bind_by_key((void *)state->resource_23c);
        depth = screen_depth_map_range(entry->depth);
        mode = (state->table_260->flags & 0x4000) == 0;
        textured = 1;
    } else {
        depth = screen_depth_map_range(lbl_803494CC);
        mode = 1;
        textured = 0;
    }

    indices[0] = (u8)state->channels[0];
    indices[1] = (u8)state->channels[1];
    indices[2] = (u8)state->channels[2];
    indices[3] = (u8)state->channels[3];
    color = *(u32 *)indices;
    {
        u32 *colors = allocation->colors;
        colors[0] = color;
        colors[1] = color;
        colors[2] = color;
        colors[3] = color;
    }

    {
        u32 context[10];
        draw_context_copy_current(context);
        context[7] = *(u32 *)((u8 *)state + 0x30);
        context[8] = *(u32 *)((u8 *)state + 0x34);
        context[9] = *(u32 *)((u8 *)state + 0x2c);
        draw_context_push(context);
    }

    if (textured != 0) render_set_texture_filter(0x2000);
    if (textured != 0) {
        OverlayActorDrawQuadTexturedVertex *vertex = sprite_vertices;
        for (i = 0; i < 4; i++) {
            s32 index_value = index_words[i];
            vertex->x = allocation->positions[index_value * 2];
            vertex->y = allocation->positions[index_value * 2 + 1];
            vertex->z = depth;
            vertex->u = (f32)allocation->texcoords[index_value * 2] *
                        lbl_803494D0;
            vertex->v = (f32)allocation->texcoords[index_value * 2 + 1] *
                        lbl_803494D0;
            vertex->color = allocation->colors[index_value];
            vertex++;
        }
        primitive_textured_strip_2d(sprite_vertices, 4, mode);
    } else {
        OverlayActorDrawQuadFlatVertex *vertex = coloured_strip_vertices;
        for (i = 0; i < 4; i++) {
            s32 index_value = index_words[i];
            vertex[i].x = allocation->positions[index_value * 2];
            vertex[i].y = allocation->positions[index_value * 2 + 1];
            vertex[i].z = depth;
            vertex[i].color = allocation->colors[index_value];
        }
        primitive_coloured_strip_2d(coloured_strip_vertices, 4, mode);
    }

    draw_context_pop(0);
}
