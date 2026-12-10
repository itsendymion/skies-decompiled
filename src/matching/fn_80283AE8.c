typedef unsigned char u8;
typedef signed int s32;

typedef struct {
    char pad_00[0x90];
    u8 value_90;
    char pad_91[0x63];
} Record80283AE8;

extern Record80283AE8 *lbl_80347D8C;

u8 fn_80283AE8(s32 index) {
    return lbl_80347D8C[index].value_90;
}
