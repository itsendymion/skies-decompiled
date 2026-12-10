typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Record {
    char pad_00[0x24];
    u32 flags_24[4];
    char pad_34[0xC0];
} Record;

extern Record *lbl_80347D8C;
extern u8 lbl_80347DB8;

void fn_80283B60(int index) {
    lbl_80347D8C[index].flags_24[lbl_80347DB8] |= 0x40;
}
