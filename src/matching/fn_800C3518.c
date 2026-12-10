typedef unsigned char u8;

typedef struct Fn800C3518Inner {
    u8 pad0[0x4];
    void *field_04;
} Fn800C3518Inner;

typedef struct Fn800C3518Outer {
    u8 pad0[0x100];
    Fn800C3518Inner *inner;
} Fn800C3518Outer;

extern void texture_cache_register_list(Fn800C3518Inner *inner);

int object_textures_register(Fn800C3518Outer *outer) {
    Fn800C3518Inner *inner = outer->inner;

    if (inner != 0 && inner->field_04 != 0) {
        texture_cache_register_list(inner);
        return 1;
    }
    return 0;
}
