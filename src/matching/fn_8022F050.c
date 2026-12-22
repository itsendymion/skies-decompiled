typedef unsigned char u8;
typedef unsigned int u32;

extern const u8 model_file_magic;

extern int fn_8025EF48(const u8 *left, const u8 *right, u32 count);
extern void chunk_edit_write_material_tree(void *object, int index, int enabled);

void chunk_edit_write_material_file(void *object, int index, int enabled) {
    if ((*(u32 *)object & 0x80000000) == 0) {
        if (fn_8025EF48(object, &model_file_magic, 4) == 0) {
            object = (u8 *)object + 8;
        } else {
            return;
        }
    }

    chunk_edit_write_material_tree(object, index, enabled);
}
