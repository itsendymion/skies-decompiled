typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;

typedef struct TextureCacheRegisterGvrDescriptor {
    void *field_00;
    s32 field_04;
    char pad_08[8];
    s32 field_10;
    s32 field_14;
    char pad_18[0x28];
} TextureCacheRegisterGvrDescriptor;

typedef struct TextureCacheRegisterGvrResource {
    char pad_00[8];
    s32 field_08;
    u16 field_0c;
    u16 field_0e;
    void *field_10;
} TextureCacheRegisterGvrResource;

typedef struct TextureCacheRegisterGvrRegistration {
    void *field_00;
    s32 field_04;
    s32 field_08;
} TextureCacheRegisterGvrRegistration;

typedef struct TextureCacheRegisterGvrCallbackArg {
    void *field_00;
    s32 field_04;
} TextureCacheRegisterGvrCallbackArg;

extern void render_texture_fill_descriptor(TextureCacheRegisterGvrDescriptor *, s32, s32, s32, s32);
extern void render_texture_fill_name(TextureCacheRegisterGvrRegistration *, s32, s32, s32);
extern s32 texture_list_load_all(TextureCacheRegisterGvrCallbackArg *);
extern s32 render_texture_release_by_key(void *);

s32 texture_cache_register_gvr(TextureCacheRegisterGvrRegistration *arg0, s32 arg1,
                TextureCacheRegisterGvrResource *arg2) {
    TextureCacheRegisterGvrCallbackArg registration;
    u8 descriptor[0x44];
    void **list;
    s8 *base;
    s8 *candidate;
    u32 offset;
    s32 found;
    s32 result;
    render_texture_fill_descriptor((TextureCacheRegisterGvrDescriptor *)descriptor, (s32)&arg2->field_10,
                arg2->field_08, arg2->field_0c, arg2->field_0e);
    render_texture_fill_name(arg0, (s32)descriptor, arg1, 0x40800000);
    list = (void **)arg0->field_00;
    base = *(s8 **)list;
    offset = 0;
    found = 0;
    do {
        candidate = base - offset;
        if (candidate[0] == 'G' && candidate[1] == 'V' &&
            candidate[2] == 'R' && candidate[3] == 'T') {
            found = 1;
        } else {
            offset += 0x10;
        }
    } while (found == 0 && offset <= 0x20);
    if (found != 0) {
        *list = (s8 *)*list - (offset + 0x10);
    }

    registration.field_00 = arg0;
    registration.field_04 = 1;
    result = texture_list_load_all(&registration);
    if (result == -1) {
        render_texture_release_by_key((void *)arg1);
        arg0->field_08 = 0;
    }
    return result;
}
