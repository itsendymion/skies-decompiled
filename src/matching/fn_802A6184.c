typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct EffectStream {
    u32 *commands_00;
    s16 *entries_04;
    u8 pad_08[0x0C];
    f32 level_14;
} EffectStream;

typedef struct TransformState {
    u8 unknown_00[0x28];
    u32 count;
    u32 *source;
    u32 *destination;
} TransformState;

extern TransformState simple_light2_drawer;
extern s32 draw_pass;
extern s32 chunk_draw_layer;
extern u32 chunk_draw_flags;
extern u32 frame_loaded_vertex_count;
extern u8 *transformed_vertices;
extern u32 chunk_gpu_light2_vertex_kind;

extern s32 cull_test_bounding_sphere(EffectStream *stream);
extern void view_load_projection_lit(void);
extern void chunk_gpu_walk_strips_simple_light2(s16 *stream, u32 kind, void *context);

/* Runs one effect stream whose command list publishes 4-byte table entries
   from the shared buffer: optional visibility test, command-list walk, then
   display-list draw for the current pass. An empty list (terminator first)
   stores result unset (recovered retail behaviour). */
s32 chunk_gpu_draw_model_simple_light2(EffectStream *stream)
{
    u32 count;
    u32 words;
    u32 *cursor;
    u8 *base;
    u32 *table;
    u32 header;
    u32 arg;
    u32 result;
    s16 *entries;

    if ((chunk_draw_flags & 0x100) && stream->level_14 > 0.0f) {
        if (cull_test_bounding_sphere(stream) != 0) {
            return -1;
        }
    }

    base = transformed_vertices;
    if (stream->commands_00 != 0) {
        cursor = stream->commands_00;
        table = (u32 *)base;
        while (((header = *cursor) & 0xFF) != 0xFF) {
            words = header >> 16;
            arg = cursor[1];
            cursor += 2;
            count = arg >> 16;
            frame_loaded_vertex_count += count;
            simple_light2_drawer.count = count;
            result = header & 0x7FFF;
            simple_light2_drawer.source = cursor;
            simple_light2_drawer.destination = table + (arg & 0xFFFF);
            cursor += words - 1;
        }
        chunk_gpu_light2_vertex_kind = result;
    }

    entries = stream->entries_04;
    if (entries != 0) {
        view_load_projection_lit();
        switch (draw_pass) {
        case 1:
            chunk_draw_layer = 0;
            chunk_gpu_walk_strips_simple_light2(entries, chunk_gpu_light2_vertex_kind, simple_light2_drawer.source);
            break;
        case 2:
            chunk_draw_layer = 1;
            chunk_gpu_walk_strips_simple_light2(entries, chunk_gpu_light2_vertex_kind, simple_light2_drawer.source);
            break;
        case 3:
            chunk_draw_layer = 2;
            chunk_gpu_walk_strips_simple_light2(entries, chunk_gpu_light2_vertex_kind, simple_light2_drawer.source);
            break;
        case 4:
            chunk_draw_layer = 3;
            chunk_gpu_walk_strips_simple_light2(entries, chunk_gpu_light2_vertex_kind, simple_light2_drawer.source);
            chunk_draw_layer = 4;
            chunk_gpu_walk_strips_simple_light2(entries, chunk_gpu_light2_vertex_kind, simple_light2_drawer.source);
            break;
        case 5:
            chunk_draw_layer = 3;
            chunk_gpu_walk_strips_simple_light2(entries, chunk_gpu_light2_vertex_kind, simple_light2_drawer.source);
            break;
        case 6:
            chunk_draw_layer = 4;
            chunk_gpu_walk_strips_simple_light2(entries, chunk_gpu_light2_vertex_kind, simple_light2_drawer.source);
            break;
        }
    }
    return 1;
}
