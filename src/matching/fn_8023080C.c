typedef unsigned char u8;
typedef unsigned short u16;

extern const u8 model_file_magic;
extern const u8 model_file_magic_other;

extern int fn_8025EF48(const u8 *left, const u8 *right, unsigned int count);
extern int chunk_edit_find_chunk(u8 kind, void *object, u8 **cursor);
extern void chunk_edit_scroll_strip_texcoords(u8 *cursor, void *payload);

void *chunk_edit_first_drawable_chunk(u8 *target, u8 *payload, u8 *result) {
    u16 kind;
    u8 *cursor;
    u8 *object = target;

    if (fn_8025EF48(object, &model_file_magic, 4) == 0) {
        object = object + 8;
    } else if (fn_8025EF48(object, &model_file_magic_other, 4) == 0) {
        return result;
    }

    cursor = result;
    if (result == 0) {
        for (kind = 0x40; kind < 0xFF; kind++) {
            switch (kind) {
            case 0x40:
            case 0x43:
            case 0x46:
                break;
            default:
                if (chunk_edit_find_chunk((u8)kind, object, &cursor) != 0) {
                    kind = 0x100;
                }
                break;
            }
        }
        if (kind == 0xFF) {
            return 0;
        }
    }

    chunk_edit_scroll_strip_texcoords(cursor, payload);
    if (result == 0) {
        return cursor;
    }
    return result;
}
