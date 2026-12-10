typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Record {
    char pad_00[0xD0];
    u16 field_D0;
    u16 field_D2;
    char pad_D4[0x1C];
    u32 flags_F0;
} Record;

extern Record *lbl_80347D8C;

void fn_80283C58(s32 index, u8 enable) {
    if (enable == 0) {
        lbl_80347D8C[index].flags_F0 |= 0x80000000;
        lbl_80347D8C[index].field_D0 = 0x10;
        lbl_80347D8C[index].field_D2 = 0x10;
    } else {
        Record *record = &lbl_80347D8C[index];
        record->flags_F0 = (record->flags_F0 << 1) >> 1;
    }
}
