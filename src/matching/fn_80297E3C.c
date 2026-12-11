typedef unsigned int u32;
typedef unsigned char u8;

typedef struct RenderTexturePackHardwareWordsObject {
    u32 field_00;
    u32 kind_04;
    u32 field_08;
    u32 control_0C;
    u32 width_10;
    u32 height_14;
    u32 field_18;
    u32 flags_1C;
    u32 address_20;
} RenderTexturePackHardwareWordsObject;

typedef struct RenderTexturePackHardwareWordsEntry {
    u32 size_code_00;
    u32 control_04;
    u32 mode_08;
    RenderTexturePackHardwareWordsObject *object_0C;
} RenderTexturePackHardwareWordsEntry;

#define SET_REG_FIELD(reg, size, shift, value) \
    do { \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
                ((u32)(value) << (shift)); \
    } while (0)

#define SET_MASKED_FIELD(reg, mask, value) \
    do { \
        (reg) = ((u32)(value) & (mask)) | ((u32)(reg) & ~(mask)); \
    } while (0)

static inline u32 size_code(u32 size) {
    u32 code;

    if (size == 8) {
        code = 0;
    } else if (size == 0x10) {
        code = 1;
    } else if (size == 0x20) {
        code = 2;
    } else if (size == 0x40) {
        code = 3;
    } else if (size == 0x80) {
        code = 4;
    } else if (size == 0x100) {
        code = 5;
    } else if (size == 0x200) {
        code = 6;
    } else if (size == 0x400) {
        code = 7;
    }
    return code;
}

void render_texture_pack_hardware_words(RenderTexturePackHardwareWordsEntry *entry) {
    u32 code;
    u32 width_code;
    u32 height_code;
    u32 bits;
    u32 inverted;
    u32 control;
    int kind;
    RenderTexturePackHardwareWordsObject *object;

    object = entry->object_0C;

    code = 0;
    width_code = size_code(object->width_10);
    SET_REG_FIELD(code, 3, 3, width_code);
    height_code = size_code(object->height_14);
    SET_REG_FIELD(code, 3, 0, height_code);
    entry->size_code_00 = code;

    kind = (object->kind_04 >> 16) & 0xFF00;
    control = object->control_0C;
    bits = ((object->flags_1C & 1) << 31) | ((object->flags_1C & 8) << 27);
    inverted = ~(object->flags_1C & 4);
    SET_MASKED_FIELD(control, 0xC0000000, bits);
    SET_MASKED_FIELD(control, 0x04000000, inverted << 24);
    SET_MASKED_FIELD(control, 0x02000000, (object->flags_1C & 0x10) << 21);
    control = (control & 0xFF800000) | (object->address_20 >> 3);

    switch (kind) {
    case 0x500:
    case 0x600:
    case 0x1300:
    case 0x1400:
        SET_MASKED_FIELD(control, 0x07E00000, (entry->mode_08 & 0x3F) << 21);
        break;
    case 0x700:
    case 0x800:
    case 0x1500:
    case 0x1600:
        SET_MASKED_FIELD(control, 0x07E00000, (entry->mode_08 & 0x30) << 21);
        break;
    }
    entry->control_04 = control;
}
