typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Record80283B88 {
    char pad_00[0x24];
    u32 flags_24[4];
    char pad_34[4];
    u32 values_38[4];
    char pad_48[0x9C];
    u8 active_E4;
    char pad_E5[0xF];
} Record80283B88;

extern Record80283B88 *lbl_80347D8C;
extern u8 lbl_80347DB8;

void fn_80283B88(s32 index, u32 value) {
    Record80283B88 *record;
    u32 shifted;

    record = &lbl_80347D8C[index];
    if ((u16)value >= 0x4000U) {
        value = 0x3FFF;
    }
    if (record->active_E4 != 0xFF) {
        shifted = ((u16)value) << 4;
        if (record->values_38[record->active_E4] == shifted) {
            return;
        }
    }
    shifted = ((u16)value) << 4;
    record->values_38[lbl_80347DB8] = shifted;
    record->flags_24[lbl_80347DB8] |= 8;
    record->active_E4 = lbl_80347DB8;
}
