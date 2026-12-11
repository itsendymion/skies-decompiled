typedef unsigned short u16;
typedef unsigned char u8;
typedef signed int s32;

typedef struct VertexSetCopyPositionsRecord {
    u8 *source;
    float *destination;
    s32 count;
} VertexSetCopyPositionsRecord;

extern s32 ninja_vertex_stride_words(u8 type);

s32 vertex_set_copy_positions(VertexSetCopyPositionsRecord *records, s32 count) {
    s32 type;
    s32 advance;
    s32 element_count;
    s32 total;
    float *destination;
    u8 *source;
    u8 *payload;
    s32 stride;

    if (count == 0) {
        return 0;
    }

    total = 0;
    do {
        u8 *entry = records->source;

        if (entry != 0) {
            source = entry;
            destination = records->destination;
            do {
                type = (u8)*(u16 *)((u8 *)source + 2);
                payload = source + 4;
                advance = *(u16 *)source;
                source = payload;
                stride = ninja_vertex_stride_words(type);
                if (stride >= 0) {
                    element_count = *(u16 *)payload;
                    payload += 4;
                } else {
                    advance = stride & 0xFFFF;
                }

                if (stride > 0) {
                    float *input = (float *)payload;

                    total += element_count;
                    do {
                        destination[1] = input[0];
                        destination[2] = input[1];
                        destination[3] = input[2];
                        element_count--;
                        input += stride;
                        destination = (float *)((u8 *)destination + 0x1C);
                    } while (element_count > 0);
                }

                source += advance * 4;
            } while (type != 0xFF);
        }

        records++;
        count--;
    } while (count > 0);

    return total;
}
