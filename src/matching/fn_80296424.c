typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

extern void DCFlushRange(void *addr, unsigned long length);

void vertex_stream_blend_between_keys(u8 *dst, u8 *src0, u8 *src1, f32 weight, s32 format_count) {
    u8 *out = dst;
    f32 inverse = 1.0f - weight;
    s32 format = format_count >> 16;
    s32 count = format_count & 0xFFFF;

    do {
        if (format & 0x1) {
            if (format & 0x10) {
                ((f32 *)out)[0] = ((f32 *)src0)[0] * inverse + ((f32 *)src1)[0] * weight;
                ((f32 *)out)[1] = ((f32 *)src0)[1] * inverse + ((f32 *)src1)[1] * weight;
                ((f32 *)out)[2] = ((f32 *)src0)[2] * inverse + ((f32 *)src1)[2] * weight;
                src1 += 12;
                src0 += 12;
            }
            out += 12;
        }

        if (format & 0x2) {
            if (format & 0x20) {
                ((f32 *)out)[0] = ((f32 *)src0)[0] * inverse + ((f32 *)src1)[0] * weight;
                ((f32 *)out)[1] = ((f32 *)src0)[1] * inverse + ((f32 *)src1)[1] * weight;
                ((f32 *)out)[2] = ((f32 *)src0)[2] * inverse + ((f32 *)src1)[2] * weight;
                src1 += 12;
                src0 += 12;
            }
            out += 12;
        }

        if (format & 0x4) {
            if (format & 0x40) {
                out[0] = (u8)(src0[0] * inverse + src1[0] * weight);
                out[1] = (u8)(src0[1] * inverse + src1[1] * weight);
                out[2] = (u8)(src0[2] * inverse + src1[2] * weight);
                out[3] = (u8)(src0[3] * inverse + src1[3] * weight);
                src1 += 4;
                src0 += 4;
            }
            out += 4;
        }

        if (format & 0x8) {
            out += 4;
        }
        } while (--count != 0);

    DCFlushRange(dst, out - dst);
}
