typedef unsigned short u16;
typedef unsigned char u8;
typedef signed int s32;

typedef struct VertexSetWriteBackRecord {
    u8 *destination;
    float *source;
    s32 count;
} VertexSetWriteBackRecord;

extern s32 ninja_vertex_stride_words(u8 type);

s32 vertex_set_write_back(VertexSetWriteBackRecord *records, s32 count) {
    s32 type;
    s32 advance;
    s32 element_count;
    s32 total;
    float *source;
    u8 *destination;
    u8 *payload;
    s32 stride;

    if (count == 0) {
        return 0;
    }

    total = 0;
    do {
        u8 *entry = records->destination;

        if (entry != 0) {
            destination = entry;
            source = records->source;
            do {
                type = (u8)*(u16 *)((u8 *)destination + 2);
                payload = destination + 4;
                advance = *(u16 *)destination;
                destination = payload;
                stride = ninja_vertex_stride_words(type);
                if (stride >= 0) {
                    element_count = *(u16 *)payload;
                    payload += 4;
                } else {
                    advance = stride & 0xFFFF;
                }

                if (stride > 0) {
                    float *output = (float *)payload;

                    total += element_count;
                    do {
                        output[0] = source[1];
                        output[1] = source[2];
                        output[2] = source[3];
                        element_count--;
                        source = (float *)((u8 *)source + 0x1C);
                        output += stride;
                    } while (element_count > 0);
                }

                destination += advance * 4;
            } while (type != 0xFF);
        }

        records++;
        count--;
    } while (count > 0);

    return total;
}
