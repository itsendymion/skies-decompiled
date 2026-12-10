typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct TransformState {
    u8 unknown_00[0x28];
    u32 count;
    const f32 *source;
    f32 *destination;
} TransformState;

extern TransformState simple_light2_drawer;
extern u32 frame_loaded_vertex_count;
extern u32 frame_cpu_vertex_count;

extern void vertex_transform_position_normal_pairs(u32 count, f32 *dst, const f32 *src);
extern void vertex_transform_position_normal_records_copy(u32 count, f32 *dst, const f32 *src);
extern void vertex_transform_weighted(u32 count, f32 *dst, const f32 *src, u32 mode);
extern void vertex_transform_position_normal_records(u32 count, f32 *dst, const f32 *src);
extern void vertex_transform_packed_points(u32 count, void *output, const void *input);
extern void vertex_transform_points_copy(u32 count, f32 *dst, const f32 *src);
extern void vertex_transform_points(u32 count, f32 *dst, const f32 *src);

/* Runs one vertex-transform command list into the vertex buffer at base and
   returns the mode of the last command. An empty list (terminator first)
   returns result unset (recovered retail behaviour). */
u32 chunk_cpu_transform_vertices_effect(u32 *cursor, void *base)
{
    u8 *vertices = base;
    u32 words;
    u32 command;
    u32 arg;
    u32 result;
    u32 count;
    u32 index;

    while (((command = *cursor) & 0xFF) != 0xFF) {
        words = command >> 16;
        arg = cursor[1];
        count = arg >> 16;
        index = arg & 0xFFFF;
        result = command & 0x7FFF;
        cursor += 2;
        simple_light2_drawer.count = count;
        simple_light2_drawer.source = (const f32 *)cursor;
        frame_loaded_vertex_count += count;
        frame_cpu_vertex_count += count;
        switch (command & 0xFF) {
        case 0x29:
            simple_light2_drawer.destination = (f32 *)(vertices + index * 24);
            vertex_transform_position_normal_pairs(count, simple_light2_drawer.destination, (const f32 *)cursor);
            break;
        case 0x2A:
            simple_light2_drawer.destination = (f32 *)(vertices + index * 28);
            vertex_transform_position_normal_records_copy(count, simple_light2_drawer.destination, (const f32 *)cursor);
            break;
        case 0x2C:
            simple_light2_drawer.destination = (f32 *)(vertices + index * 24);
            vertex_transform_weighted(count, simple_light2_drawer.destination, (const f32 *)cursor, result);
            result = 0x29;
            break;
        case 0x2B:
            simple_light2_drawer.destination = (f32 *)(vertices + index * 28);
            vertex_transform_position_normal_records(count, simple_light2_drawer.destination, (const f32 *)cursor);
            break;
        case 0x22:
            simple_light2_drawer.destination = (f32 *)(vertices + index * 12);
            vertex_transform_packed_points(count, simple_light2_drawer.destination, cursor);
            break;
        case 0x24:
            simple_light2_drawer.destination = (f32 *)(vertices + index * 16);
            vertex_transform_points_copy(count, simple_light2_drawer.destination, (const f32 *)cursor);
            break;
        case 0x23:
            simple_light2_drawer.destination = (f32 *)(vertices + index * 16);
            vertex_transform_points(count, simple_light2_drawer.destination, (const f32 *)cursor);
            break;
        }
        cursor += words - 1;
    }
    return result;
}
