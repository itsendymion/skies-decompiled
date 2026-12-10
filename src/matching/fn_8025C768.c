typedef unsigned char u8;
typedef unsigned int u32;

extern void fn_8025C834(u8 *dst, const u8 *src, u32 count);
extern void fn_8025C8E4(u8 *dst, const u8 *src, u32 count);
extern void fn_8025C9A8(u8 *dst, const u8 *src, u32 count);
extern void fn_8025CA54(u8 *dst, const u8 *src, u32 count);

void *fn_8025C768(void *dst, const void *src, u32 count) {
    u8 *dst_bytes = (u8 *)dst;
    const u8 *src_bytes = (const u8 *)src;
    const u8 *src_cursor;
    u8 *dst_cursor;
    u8 value;
    int backwards = (u32)dst_bytes > (u32)src_bytes;

    if (count >= 0x20) {
        if ((((u32)dst_bytes ^ (u32)src_bytes) & 3) != 0) {
            if (backwards == 0) {
                fn_8025C8E4(dst_bytes, src_bytes, count);
            } else {
                fn_8025C834(dst_bytes, src_bytes, count);
            }
        } else {
            if (backwards == 0) {
                fn_8025CA54(dst_bytes, src_bytes, count);
            } else {
                fn_8025C9A8(dst_bytes, src_bytes, count);
            }
        }
        return dst;
    }

    if (backwards == 0) {
        src_cursor = (const u8 *)((u32)src_bytes - 1);
        dst_cursor = (u8 *)((u32)dst_bytes - 1);
        count++;
        while (--count != 0) {
            value = *++src_cursor;
            *++dst_cursor = value;
        }
    } else {
        src_cursor = (const u8 *)((u32)src_bytes + count);
        dst_cursor = (u8 *)((u32)dst_bytes + count);
        count++;
        while (--count != 0) {
            value = *--src_cursor;
            *--dst_cursor = value;
        }
    }

    return dst;
}
