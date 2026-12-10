typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Record {
    char pad_00[0x24];
    u32 flags_24;
    char pad_28[0xA4];
    u16 field_CC;
    u16 field_CE;
    char pad_D0[0x24];
} Record;

extern Record *lbl_80347D8C;
extern u16 lbl_803469E0;
extern u16 lbl_803469E8;

void fn_80283C00(int index, u8 selector) {
    Record *record;

    record = &lbl_80347D8C[index];
    record->field_CC = (&lbl_803469E0)[selector];
    record->flags_24 |= 0x100;
}

void fn_80283C2C(int index, u8 selector) {
    Record *record;

    record = &lbl_80347D8C[index];
    record->field_CE = (&lbl_803469E8)[selector];
    record->flags_24 |= 0x80;
}
