typedef struct {
    unsigned char pad_0[0x1C];
    void *field_1C;
} Unk80346500;

extern Unk80346500 default_texture_header;
extern unsigned char default_image[];

extern int render_texture_format_and_size(void *state, unsigned int width, unsigned int height, unsigned int flags);

void material_setup_default_texture(void *arg0, unsigned int width, unsigned int height, unsigned int flags) {
    if (arg0 == 0) {
        render_texture_format_and_size(&default_texture_header, 0x80, 0x80, 0xe);
        default_texture_header.field_1C = default_image;
    } else {
        render_texture_format_and_size(&default_texture_header, width, height, flags);
        default_texture_header.field_1C = arg0;
    }
}
