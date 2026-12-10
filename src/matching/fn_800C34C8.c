typedef unsigned char u8;

typedef struct Fn800C34C8Inner {
    u8 pad_00[0x04];
    void *field_04;
} Fn800C34C8Inner;

typedef struct Fn800C34C8Middle {
    u8 pad_00[0x20];
    Fn800C34C8Inner *inner_20;
} Fn800C34C8Middle;

typedef struct Fn800C34C8Outer {
    u8 pad_000[0x1C8];
    Fn800C34C8Middle *middle_1C8;
} Fn800C34C8Outer;

extern void texture_cache_register_list(Fn800C34C8Inner *inner);

int field_object_register_textures(Fn800C34C8Outer *outer) {
    Fn800C34C8Middle *middle = outer->middle_1C8;

    if (middle != 0 && middle->inner_20 != 0 &&
        middle->inner_20->field_04 != 0) {
        texture_cache_register_list(middle->inner_20);
        return 1;
    }
    return 0;
}
