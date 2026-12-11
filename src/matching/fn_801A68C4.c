typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;

typedef struct CardMenuBuildSaveImageInner {
    char pad_000[0x10];
    u16 value_010;
    char pad_012[0x1C6];
    int flag_1D8;
    u16 value_1DC;
    u16 value_1DE;
    int value_1E0;
    u16 value_1E4;
    u8 bytes_1E6[4];
} CardMenuBuildSaveImageInner;

typedef struct Fn801A68C4Resource Fn801A68C4Resource;

typedef struct CardMenuBuildSaveImageOwner {
    char pad_00[0x24];
    CardMenuBuildSaveImageInner *inner_24;
    Fn801A68C4Resource *resource_28;
} CardMenuBuildSaveImageOwner;

extern s8 script_byte_variables[];
extern Fn801A68C4Resource *save_build_image_from_game(void);

void card_menu_build_save_image(CardMenuBuildSaveImageOwner *owner) {
    owner->resource_28 = save_build_image_from_game();
    *(u16 *)((char *)owner->resource_28 + 0x31E8) = owner->inner_24->value_010;
    *(u16 *)((char *)owner->resource_28 + 0x31EA) = script_byte_variables[0x32];
    owner->inner_24->value_1E0 = 0;
    *(int *)((char *)owner->resource_28 + 0x31EC) = 0;
    owner->inner_24->flag_1D8 = 1;
    owner->inner_24->value_1DC =
        *(u16 *)((char *)owner->resource_28 + 0x31EA);
    owner->inner_24->value_1DE = owner->inner_24->value_010;
    owner->inner_24->value_1E0 =
        *(int *)((char *)owner->resource_28 + 0x31EC);
    owner->inner_24->value_1E4 =
        *(s8 *)((char *)owner->resource_28 + 0x1B);
    owner->inner_24->bytes_1E6[0] = *((u8 *)owner->resource_28 + 0x338);
    owner->inner_24->bytes_1E6[1] = *((u8 *)owner->resource_28 + 0x339);
    owner->inner_24->bytes_1E6[2] = *((u8 *)owner->resource_28 + 0x33A);
    owner->inner_24->bytes_1E6[3] = *((u8 *)owner->resource_28 + 0x33B);
}
