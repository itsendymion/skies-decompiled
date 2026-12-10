typedef unsigned char u8;

typedef struct {
    u8 pad_0[0xC];
    u8 *field_C;
} Unk80298700;

int render_texture_free_image(void *arg0);

int render_texture_free_slot_image(Unk80298700 *arg0) {
    int ret;
    int result;

    result = render_texture_free_image(arg0->field_C + 4);
    ret = 1;
    if (result != 0) {
        ret = -1;
    }

    return ret;
}
