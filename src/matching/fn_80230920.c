typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern void fn_80232E94(void *start, u32 length);
extern void fn_8024DA8C(void);

void chunk_edit_scroll_strip_texcoords(s16 *cursor, s16 *offset)
{
    s32 kind;
    s16 *start;
    s16 count;
    s16 i;
    s16 length;
    s16 stride;
    s16 n;
    s16 m;
    s8 wrap_y;
    s8 wrap_x;
    s16 *p;

    p = cursor + 3;
    count = cursor[2] & 0x3FFF;
    stride = (u8)(cursor[2] >> 14);
    kind = (u8)cursor[0];
    wrap_y = 0;
    start = p;
    wrap_x = 0;
    n = count;
    m = count;
    switch (kind) {
    case 0x41:
    case 0x42:
    case 0x44:
    case 0x45:
    case 0x47:
    case 0x48:
        for (; n != 0; n--) {
            length = *p++;
            if (length < 0) {
                length *= -1;
            }
            for (i = 0; i < length; i++) {
                p[1] += offset[0];
                if (offset[0] > 0 && p[1] >= 0x200) {
                    wrap_x = -1;
                } else if (offset[0] < 0 && p[1] <= -0x200) {
                    wrap_x = 1;
                }
                p[2] += offset[1];
                if (offset[1] > 0 && p[2] >= 0x200) {
                    wrap_y = -1;
                } else if (offset[1] < 0 && p[2] <= -0x200) {
                    wrap_y = 1;
                }
                p += 3;
                switch (kind) {
                case 0x44:
                case 0x45:
                    p += 3;
                    break;
                case 0x47:
                case 0x48:
                    p += 2;
                    break;
                }
                if (i >= 2) {
                    p += stride;
                }
            }
        }
        break;
    }
    if (wrap_x != 0 || wrap_y != 0) {
        p = start;
        switch (kind) {
        case 0x41:
        case 0x42:
        case 0x44:
        case 0x45:
        case 0x47:
        case 0x48:
            for (; m != 0; m--) {
                length = *p++;
                if (length < 0) {
                    length *= -1;
                }
                for (i = 0; i < length; i++) {
                    p[1] += wrap_x * 0x200;
                    p[2] += wrap_y * 0x200;
                    p += 3;
                    switch (kind) {
                    case 0x44:
                    case 0x45:
                        p += 3;
                        break;
                    case 0x47:
                    case 0x48:
                        p += 2;
                        break;
                    }
                    if (i >= 2) {
                        p += stride;
                    }
                }
            }
            break;
        }
    }
    fn_80232E94(start, (u8 *)p - (u8 *)start);
    fn_8024DA8C();
}
