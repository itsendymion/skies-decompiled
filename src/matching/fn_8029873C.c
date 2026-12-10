typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;

typedef struct {
    u8 pad_0[0xC];
    u8 *field_C;
} Unk8029873C;

typedef struct {
    u8 *field_0;
    u16 field_4;
    u16 field_6;
} Unk8029873CArg1;

extern s32 texture_cache_error[];

int render_texture_setup_and_allocate(void *arg0, u16 arg1, u16 arg2, void *arg3);

int render_texture_build_new_record(Unk8029873C *arg0, Unk8029873CArg1 *arg1) {
    if (render_texture_setup_and_allocate(arg0->field_C + 4, arg1->field_4, arg1->field_6, arg1->field_0) != 0) {
        texture_cache_error[2] = 6;
        return -1;
    }

    return 1;
}
