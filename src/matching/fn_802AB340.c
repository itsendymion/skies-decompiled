typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern s16 *define_chunk_strips[];
extern s32 open_define_chunks;
extern s32 chunk_scan_attribute_8_seen;

void chunk_scan_flagged_strip(s16 *cursor) {
    s16 word;
    s16 op;
    s16 count;
    u16 length;
    s16 attr;

    while ((word = *cursor++) != 0xFF) {
        op = word & 0xFF;
        if (op < 8) {
            switch (op) {
            case 4:
                define_chunk_strips[(s16)((word >> 8) & 0xFF)] = cursor;
                open_define_chunks++;
                return;
            case 5:
                chunk_scan_flagged_strip(define_chunk_strips[(s16)((word >> 8) & 0xFF)]);
                open_define_chunks--;
                break;
            case 3:
                break;
            }
        } else if (op < 0x10) {
            cursor++;
            if ((*cursor & 0x18) != 0) {
                cursor += 8;
            }
        } else if (op < 0x40) {
            count = *cursor++;
            cursor += count;
        } else {
            length = *(u16 *)cursor;
            cursor += 2;
            attr = (word >> 8) & 8;
            if ((attr & 8) != 0) {
                chunk_scan_attribute_8_seen = 1;
            }
            cursor += length - 1;
        }
    }
}
