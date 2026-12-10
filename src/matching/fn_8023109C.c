typedef unsigned int u32;

extern u32 draw_command_current[];
extern u32 frame_loaded_vertex_count;
extern u32 frame_cpu_vertex_count;

extern void vertex_transform_position_normal_records_copy(u32, void *, void *);

int draw_command_stream_walk(u32 *cursor, char *base) {
    u32 *record;
    u32 stride;
    u32 result;

    record = draw_command_current;
    while ((cursor[0] & 0xFF) != 0xFF) {
        u32 header;
        u32 value;
        u32 size;
        u32 offset;

        header = cursor[0];
        value = cursor[1];
        cursor += 2;
        size = value >> 16;
        frame_loaded_vertex_count += size;
        stride = header >> 16;
        offset = value & 0xFFFF;
        record[0] = size;
        result = header & 0x7FFF;
        record[1] = (u32)cursor;
        frame_cpu_vertex_count += size;

        if ((int)(header & 0xFF) == 0x2A) {
            record[2] = (u32)(base + offset * 0x1C);
            vertex_transform_position_normal_records_copy(size, (void *)record[2], cursor);
        }

        cursor += stride - 1;
    }

    return result;
}
