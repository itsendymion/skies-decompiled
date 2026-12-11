typedef unsigned short u16;
typedef unsigned char u8;
typedef signed int s32;

typedef struct VertexSetCopyPositionsRecord {
    u8 *source;
    float *destination;
    s32 count;
} VertexSetCopyPositionsRecord;

extern s32 ninja_vertex_stride_words(u8 type);

s32 ninja_copy_positions(float *output, u8 *data, s32 limit) {
    s32 type;
    s32 advance;
    s32 element_count;
    s32 stride;
    u8 *source;
    float *destination;
    u8 *payload;
    s32 total;
    if (data == 0 || limit == 0) return 0;
    destination = output;
    source = data;
    total = 0;
    do {
        type = (u8)*(u16 *)(source + 2);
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
            do {
                destination[0] = input[0];
                destination[1] = input[1];
                destination[2] = input[2];
                input += stride;
                destination += 3;
            } while (--element_count > 0 && ++total < limit);
        }
        source += advance * 4;
    } while (type != 0xFF && total < limit);
    return total;
}
