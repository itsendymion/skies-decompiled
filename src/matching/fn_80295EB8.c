typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct StateRecord {
    u32 word0;
    f32 value;
    u32 word8;
    s32 wordC;
    u8 *word10;
    u32 word14;
    u32 field18;
} StateRecord;

extern u8 **vertex_blend_resource;
extern u8 *vertex_stream_work_area;
extern StateRecord *vertex_stream_active;

extern void vertex_stream_blend_attribute_chunk(void *data, u32 format);
extern void motion_find_keys_32bit(void *item, u32 kind, u32 value,
                        void **first, void **second, f32 *metric,
                        f32 scale);

void vertex_stream_blend_chunks(void *arg0) {
    StateRecord *state;
    s32 index;
    u32 *cursor;

    index = 0;
    cursor = *(u32 **)arg0;
    while (index < (state = vertex_stream_active)->wordC) {
        u32 value;
        u32 table_offset;
        u32 offset;

        table_offset = *(u32 *)(*(u8 **)state->word10 + 4);
        table_offset <<= 3;
        value = *(u16 *)(*vertex_blend_resource + table_offset + 4);
        state->field18 = value;
        offset = value << 4;

        state = vertex_stream_active;
        if (state->word14 != *(u32 *)(vertex_stream_work_area + offset)) {
            f32 metric;
            void *second;
            void *first;

            motion_find_keys_32bit(*(void **)state->word10, 8,
                        *(u16 *)(state->word10 + 4),
                        &first, &second, &metric, state->value);
            *(u32 *)(vertex_stream_work_area + offset) = vertex_stream_active->word14;
            *(u32 *)(vertex_stream_work_area + offset + 4) = ((u32 *)first)[1];
            *(u32 *)(vertex_stream_work_area + offset + 8) = ((u32 *)second)[1];
            *(f32 *)(vertex_stream_work_area + offset + 12) = metric;
        }

        {
            u32 packed;

            packed = *cursor;
            cursor += 2;
            vertex_stream_blend_attribute_chunk(cursor, packed & 0xFF);
            cursor += ((packed >> 16) - 1);
        }
        index++;
        state = vertex_stream_active;
        state->word10 += 8;
    }
}
