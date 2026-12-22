typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TexturePaletteObject {
    u8 field_00[8];
    u32 data_offset;
    u8 field_0C[0x17];
    u8 data_relocated;
} TexturePaletteObject;

typedef struct TexturePaletteRecord {
    TexturePaletteObject *texture;
    TexturePaletteObject *palette;
} TexturePaletteRecord;

typedef struct TexturePalette {
    u32 version;
    u32 count;
    TexturePaletteRecord *records;
} TexturePalette;

extern const char save_menu_source_name[];
extern const char save_menu_tpl_message[];
extern void boot_report_fatal_error(const char *file, int line, const char *format, ...);

/* Relocates a loaded texture/palette file in place: turns the record table
 * and each entry's offsets into pointers, once per entry.
 */
void save_menu_relocate_tpl(TexturePalette *texture_palette) {
    u16 i;

    /* bad version is only reported; relocation continues */
    if (texture_palette->version != 0x20AF30) {
        boot_report_fatal_error(save_menu_source_name, 353, save_menu_tpl_message);
    }

    texture_palette->records =
        (TexturePaletteRecord *)((u32)texture_palette->records + (u32)texture_palette);
    for (i = 0; i < texture_palette->count; i++) {
        TexturePaletteObject *object;

        object = texture_palette->records[i].texture;
        if (object != 0) {
            texture_palette->records[i].texture =
                (TexturePaletteObject *)((u8 *)texture_palette + (u32)object);
            object = texture_palette->records[i].texture;
            if (object->data_relocated == 0) {
                object->data_offset = (u32)texture_palette + object->data_offset;
                texture_palette->records[i].texture->data_relocated = 1;
            }
        }

        object = texture_palette->records[i].palette;
        if (object != 0) {
            texture_palette->records[i].palette =
                (TexturePaletteObject *)((u8 *)texture_palette + (u32)object);
            object = texture_palette->records[i].palette;
            /* palettes keep their relocated flag at +0x02, textures at +0x23 */
            if (object->field_00[2] == 0) {
                object->data_offset = (u32)texture_palette + object->data_offset;
                texture_palette->records[i].palette->field_00[2] = 1;
            }
        }
    }
}
