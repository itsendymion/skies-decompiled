typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void chunk_edit_find_nth_chunk(u8 kind, void *object, u8 **cursor, int index);

int chunk_edit_material_words_count_save_restore(void *object, void *buffer, u8 mode, s8 reverse)
{
    u8 *cursor = 0;
    int index;
    u16 kind;
    int count = 0;

    for (kind = 0x10; kind < 0x20; kind++) {
        index = 1;

        do {
            chunk_edit_find_nth_chunk((u8)kind, object, &cursor, index);
            if (cursor == 0) {
                break;
            }

            switch (mode) {
            case 0:
                switch (kind) {
                case 0x11:
                case 0x13:
                case 0x15:
                case 0x17:
                    cursor += 4;
                    count++;
                    if (buffer != 0) {
                        if (reverse != 0) {
                            *(u32 *)cursor = *(u32 *)buffer;
                        } else {
                            *(u32 *)buffer = *(u32 *)cursor;
                        }
                        buffer = (u8 *)buffer + 4;
                    }
                    break;
                default:
                    break;
                }
                break;
            case 1:
                switch (kind) {
                case 0x13:
                case 0x17:
                    cursor += 8;
                    count++;
                    if (buffer != 0) {
                        if (reverse != 0) {
                            *(u32 *)cursor = *(u32 *)buffer;
                        } else {
                            *(u32 *)buffer = *(u32 *)cursor;
                        }
                        buffer = (u8 *)buffer + 4;
                    }
                    break;
                case 0x12:
                case 0x16:
                    cursor += 4;
                    count++;
                    if (buffer != 0) {
                        if (reverse != 0) {
                            *(u32 *)cursor = *(u32 *)buffer;
                        } else {
                            *(u32 *)buffer = *(u32 *)cursor;
                        }
                        buffer = (u8 *)buffer + 4;
                    }
                    break;
                default:
                    break;
                }
                break;
            case 2:
                switch (kind) {
                case 0x17:
                    cursor += 12;
                    count++;
                    if (buffer != 0) {
                        if (reverse != 0) {
                            *(u32 *)cursor = *(u32 *)buffer;
                        } else {
                            *(u32 *)buffer = *(u32 *)cursor;
                        }
                        buffer = (u8 *)buffer + 4;
                    }
                    break;
                case 0x14:
                    cursor += 4;
                    count++;
                    if (buffer != 0) {
                        if (reverse != 0) {
                            *(u32 *)cursor = *(u32 *)buffer;
                        } else {
                            *(u32 *)buffer = *(u32 *)cursor;
                        }
                        buffer = (u8 *)buffer + 4;
                    }
                    break;
                case 0x15:
                case 0x16:
                    cursor += 8;
                    count++;
                    if (buffer != 0) {
                        if (reverse != 0) {
                            *(u32 *)cursor = *(u32 *)buffer;
                        } else {
                            *(u32 *)buffer = *(u32 *)cursor;
                        }
                        buffer = (u8 *)buffer + 4;
                    }
                    break;
                default:
                    break;
                }
                break;
            default:
                break;
            }

            index++;
        } while (1);
    }

    return count;
}
