typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void chunk_edit_find_nth_chunk(u8 kind, void *object, u8 **cursor, int index);

static inline void StoreValue(u8 *cursor, int value, u32 compare, s8 flag)
{
    if (flag == 0) {
        if (*(u32 *)cursor != compare) {
            *(int *)cursor = value;
        }
    } else {
        *(int *)cursor = value;
    }
}

/* Write value into a mode/kind-selected word of every record of kinds
 * 0x10..0x1F (modes 0-2) or of kind hint (modes 3-5). A zero flag writes
 * only when the word differs from compare. */
void chunk_edit_write_material_words(void *object, int value, u32 compare, s8 flag, u8 mode, u8 hint)
{
    u8 *cursor = 0;
    int index;
    u8 kind;
    u8 end;

    if (mode >= 3) {
        end = hint + 1;
    } else {
        hint = 0x10; /* retail overwrites the parameter */
        end = 0x20;
    }
    kind = hint;
    for (; kind < end; kind++) {
        index = 1;
        do {
            chunk_edit_find_nth_chunk(kind, object, &cursor, index);
            if (cursor == 0) {
                break;
            }
            switch (mode) {
            case 0:
            case 3:
                switch (kind) {
                case 0x11:
                case 0x13:
                case 0x15:
                case 0x17:
                    cursor = cursor + 4;
                    StoreValue(cursor, value, compare, flag);
                    break;
                default:
                    break;
                }
                break;
            case 1:
            case 4:
                switch (kind) {
                case 0x13:
                case 0x17:
                    cursor = cursor + 8;
                    StoreValue(cursor, value, compare, flag);
                    break;
                case 0x12:
                case 0x16:
                    cursor = cursor + 4;
                    StoreValue(cursor, value, compare, flag);
                    break;
                default:
                    break;
                }
                break;
            case 2:
            case 5:
                switch (kind) {
                case 0x17:
                    cursor = cursor + 12;
                    StoreValue(cursor, value, compare, flag);
                    break;
                case 0x14:
                    cursor = cursor + 4;
                    StoreValue(cursor, value, compare, flag);
                    break;
                case 0x15:
                case 0x16:
                    cursor = cursor + 8;
                    StoreValue(cursor, value, compare, flag);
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
}
