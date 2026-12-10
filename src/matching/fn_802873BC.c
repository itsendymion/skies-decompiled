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
    const f32 *source;
    f32 *destination;
} TransformState;

extern TransformState bank1_drawer;
extern s32 draw_pass;
extern s32 chunk_draw_layer;
extern u32 chunk_lit_bank1_vertex_type;
extern u32 chunk_draw_flags;
extern u32 frame_loaded_vertex_count;
extern u32 frame_cpu_vertex_count;
extern u8 *transformed_vertices;

extern s32 cull_test_bounding_sphere(EffectStream *stream);
extern void vertex_transform_position_normal_pairs(u32 count, f32 *dst, const f32 *src);
extern void vertex_transform_position_normal_records_copy(u32 count, f32 *dst, const f32 *src);
extern void vertex_transform_weighted(u32 count, f32 *dst, const f32 *src, u32 mode);
extern void chunk_cpu_walk_strips_lit_bank1(s16 *stream, u32 kind, void *context);
extern void view_load_projection_lit_no_model(void);

s32 chunk_cpu_draw_model_lit_bank1(EffectStream *stream)
{
    u32 result;
    u32 words;
    u32 *cursor;
    u8 *base;
    u32 command;
    u32 count;
    u32 index;
    s16 *entries;

    if ((chunk_draw_flags & 0x100) && stream->level_14 > 0.0f) {
        if (cull_test_bounding_sphere(stream) != 0) {
            return -1;
        }
    }

    base = transformed_vertices;
    if (stream->commands_00 != 0) {
        cursor = stream->commands_00;
        while (((command = *cursor) & 0xFF) != 0xFF) {
            words = command >> 16;
            count = cursor[1] >> 16;
            index = cursor[1] & 0xFFFF;
            result = command & 0x7FFF;
            cursor += 2;
            bank1_drawer.count = count;
            bank1_drawer.source = (const f32 *)cursor;
            frame_loaded_vertex_count += count;
            frame_cpu_vertex_count += count;
            switch (command & 0xFF) {
            case 0x29:
                bank1_drawer.destination = (f32 *)(base + index * 24);
                vertex_transform_position_normal_pairs(count, bank1_drawer.destination, (const f32 *)cursor);
                break;
            case 0x2A:
                bank1_drawer.destination = (f32 *)(base + index * 28);
                vertex_transform_position_normal_records_copy(count, bank1_drawer.destination, (const f32 *)cursor);
                break;
            case 0x2C:
                bank1_drawer.destination = (f32 *)(base + index * 24);
                vertex_transform_weighted(count, bank1_drawer.destination, (const f32 *)cursor, result);
                result = 0x29;
                break;
            }
            cursor += words - 1;
        }
        /* An empty list (terminator first) leaves result unset: retail stores
           whatever the register held (recovered retail behaviour). */
        chunk_lit_bank1_vertex_type = result;
    }

    entries = stream->entries_04;
    if (entries != 0) {
        view_load_projection_lit_no_model();
        switch (draw_pass) {
        case 1:
            chunk_draw_layer = 0;
            chunk_cpu_walk_strips_lit_bank1(entries, chunk_lit_bank1_vertex_type, base);
            break;
        case 2:
            chunk_draw_layer = 1;
            chunk_cpu_walk_strips_lit_bank1(entries, chunk_lit_bank1_vertex_type, base);
            break;
        case 3:
            chunk_draw_layer = 2;
            chunk_cpu_walk_strips_lit_bank1(entries, chunk_lit_bank1_vertex_type, base);
            break;
        case 4:
            chunk_draw_layer = 3;
            chunk_cpu_walk_strips_lit_bank1(entries, chunk_lit_bank1_vertex_type, base);
            chunk_draw_layer = 4;
            chunk_cpu_walk_strips_lit_bank1(entries, chunk_lit_bank1_vertex_type, base);
            break;
        case 5:
            chunk_draw_layer = 3;
            chunk_cpu_walk_strips_lit_bank1(entries, chunk_lit_bank1_vertex_type, base);
            break;
        case 6:
            chunk_draw_layer = 4;
            chunk_cpu_walk_strips_lit_bank1(entries, chunk_lit_bank1_vertex_type, base);
            break;
        }
    }
    return 0;
}
