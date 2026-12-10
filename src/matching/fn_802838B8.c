typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    char pad_00[0x24];
    u32 flags[0x32];
    u8 value_EC;
    u8 pad_ED;
    u8 value_EE;
    char pad_EF[0x5];
} Record802838B8;

extern Record802838B8 *lbl_80347D8C;
extern u8 lbl_80347DB8;

void fn_802838B8(s32 index) {
    Record802838B8 *record = &lbl_80347D8C[index];

    if (record->value_EC == 1 && lbl_80347DB8 == 0) {
        record->value_EE = 1;
    }

    lbl_80347D8C[index].flags[lbl_80347DB8] |= 0x20;
}
