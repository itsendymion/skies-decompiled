typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void text_copy_shift_jis(u8 *destination, u8 *source, s16 count)
{
    u32 first;
    u32 code;
    s32 remaining;

    if ((remaining = count) <= 0) {
        return;
    }
    do {
        first = *source;
        code = first;
        if (first < 0x80) {
            source++;
        } else if (first >= 0x81 && first <= 0x98) {
            code = (u16)(first << 8) | source[1];
            source += 2;
        } else {
            code = 0x8197;
        }
        if ((u16)code >= 0x100) {
            destination[0] = (u16)code >> 8;
            destination[1] = code;
            destination += 2;
        } else {
            destination[0] = code;
            destination++;
        }
        remaining--;
        if ((u16)code == 0) {
            return;
        }
    } while (remaining > 0);
}
