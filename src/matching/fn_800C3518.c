typedef unsigned char u8;

typedef struct ObjectTexturesRegisterInner {
    u8 pad0[0x4];
    void *field_04;
} ObjectTexturesRegisterInner;

typedef struct ObjectTexturesRegisterOuter {
    u8 pad0[0x100];
    ObjectTexturesRegisterInner *inner;
} ObjectTexturesRegisterOuter;

extern void texture_cache_register_list(ObjectTexturesRegisterInner *inner);

int object_textures_register(ObjectTexturesRegisterOuter *outer) {
    ObjectTexturesRegisterInner *inner = outer->inner;

    if (inner != 0 && inner->field_04 != 0) {
        texture_cache_register_list(inner);
        return 1;
    }
    return 0;
}
