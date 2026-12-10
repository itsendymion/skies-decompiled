typedef unsigned char u8;
typedef unsigned short u16;

extern void chunk_edit_find_nth_chunk(u8 kind, void *object, u8 **cursor, int index);

void chunk_edit_write_material_list(void *object, int value, u8 mode)
{
    u8 *cursor = 0;
    int index;
    u16 kind;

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
                    cursor = cursor + 4;
                    *(int *)cursor = value;
                    break;
                default:
                    break;
                }
                break;
            case 1:
                switch (kind) {
                case 0x13:
                case 0x17:
                    cursor = cursor + 8;
                    *(int *)cursor = value;
                    break;
                case 0x12:
                case 0x16:
                    cursor = cursor + 4;
                    *(int *)cursor = value;
                    break;
                default:
                    break;
                }
                break;
            case 2:
                switch (kind) {
                case 0x17:
                    cursor = cursor + 12;
                    *(int *)cursor = value;
                    break;
                case 0x14:
                    cursor = cursor + 4;
                    *(int *)cursor = value;
                    break;
                case 0x15:
                case 0x16:
                    cursor = cursor + 8;
                    *(int *)cursor = value;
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
