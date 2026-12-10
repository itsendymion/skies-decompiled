typedef unsigned char u8;
typedef signed int s32;

typedef struct {
    char pad_00[0x9C];
    u8 value_9C;
    char pad_9D[0x57];
} Record80283AD4;

extern Record80283AD4 *lbl_80347D8C;

u8 fn_80283AD4(s32 index) {
    return lbl_80347D8C[index].value_9C;
}
