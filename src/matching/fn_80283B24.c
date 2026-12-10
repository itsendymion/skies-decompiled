typedef signed int s32;
typedef unsigned char u8;

typedef struct Record {
    u8 pad_0[0xD4];
    u8 active_D4;
    u8 pad_D5[0x1F];
} Record;

extern Record *lbl_80347D8C;
extern u8 lbl_80347DB8;

void fn_8027EFF0(Record *record, s32 value);

void fn_80283B24(s32 index, s32 value)
{
    lbl_80347D8C[index].active_D4 = lbl_80347DB8;
    fn_8027EFF0(&lbl_80347D8C[index], value);
}
