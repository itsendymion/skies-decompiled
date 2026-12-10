typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;

typedef struct Fn80129CA8NameBlock {
    u8 pad_00[0x24];
    char name_24[1];
} Fn80129CA8NameBlock;

typedef struct Fn80129CA8Data {
    u8 pad_00[0x17A];
    u16 field_17A;
    u8 pad_17C[0x4C];
    Fn80129CA8NameBlock *name_block_1C8;
} Fn80129CA8Data;

extern const char ship_warp_sound_bank[];
extern char *fn_8025F120(char *dst, const char *src);
extern s32 fn_8025EF88(const char *left, const char *right);
extern void ship_diagnostic_format(const char *message, s32 index);

s32 ship_resource_name_prefix_class(Fn80129CA8Data *data) {
    char name[0x38];
    const char *const messages = ship_warp_sound_bank;

    fn_8025F120(name, data->name_block_1C8->name_24);
    name[8] = 0;

    if (fn_8025EF88(name, messages + 0x7C) == 0) {
        return 0;
    }

    if (fn_8025EF88(name, messages + 0x58) == 0) {
        return 1;
    }

    ship_diagnostic_format(messages + 0x88, data->field_17A);
    return 0;
}
