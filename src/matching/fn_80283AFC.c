typedef unsigned short u16;
typedef signed int s32;

typedef struct {
    char pad_00[0x70];
    u16 value_70;
    char pad_72[0x82];
} Record80283AFC;

extern Record80283AFC *lbl_80347D8C;

u16 fn_80283AFC(s32 index) {
    return lbl_80347D8C[index].value_70;
}
