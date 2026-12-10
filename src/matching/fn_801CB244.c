typedef unsigned short u16;
typedef unsigned char u8;
typedef signed int s32;

typedef union Scalar {
    float value;
    s32 bits;
} Scalar;

extern s32 ninja_vertex_stride_words(u8 type);

s32 ninja_gather_distinct_positions(Scalar *output, u8 *data, s32 limit) {
    Scalar *previous;
    s32 type;
    s32 stride;
    s32 advance;
    u8 *payload;
    if (data == 0 || limit == 0) return 0;
    {
        s32 element_count;
        u8 *source;
        Scalar *destination;
        s32 total;
        destination = output;
        source = data;
        total = 0;
        do {
            type = *(u16 *)(source + 2) & 0xFF;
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
                Scalar *input;
                input = (Scalar *)payload;
                do {
                    s32 i;
                    previous = output;
                    for (i = 0; i < total; previous += 3, i++) {
                        if (previous[0].bits == input[0].bits &&
                            previous[1].bits == input[1].bits &&
                            previous[2].bits == input[2].bits) {
                            break;
                        }
                    }
                    if (i == total) {
                        destination[0].value = input[0].value;
                        destination[1].value = input[1].value;
                        destination[2].value = input[2].value;
                        destination += 3;
                        total++;
                    }
                    input += stride;
                } while (--element_count > 0 && total < limit);
            }
            source += advance * 4;
        } while (type != 0xFF && total < limit);
        return total;
    }
}
