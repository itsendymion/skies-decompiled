typedef unsigned char u8;

typedef struct FieldObjectRegisterTexturesInner {
    u8 pad_00[0x04];
    void *field_04;
} FieldObjectRegisterTexturesInner;

typedef struct FieldObjectRegisterTexturesMiddle {
    u8 pad_00[0x20];
    FieldObjectRegisterTexturesInner *inner_20;
} FieldObjectRegisterTexturesMiddle;

typedef struct FieldObjectRegisterTexturesOuter {
    u8 pad_000[0x1C8];
    FieldObjectRegisterTexturesMiddle *middle_1C8;
} FieldObjectRegisterTexturesOuter;

extern void texture_cache_register_list(FieldObjectRegisterTexturesInner *inner);

int field_object_register_textures(FieldObjectRegisterTexturesOuter *outer) {
    FieldObjectRegisterTexturesMiddle *middle = outer->middle_1C8;

    if (middle != 0 && middle->inner_20 != 0 &&
        middle->inner_20->field_04 != 0) {
        texture_cache_register_list(middle->inner_20);
        return 1;
    }
    return 0;
}
