typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Record {
    u8 pad_00[0xAC];
    u32 field_AC;
    u32 field_B0;
    u32 field_B4;
    u32 field_B8;
} Record;

extern Record lbl_8033A598[];

void fn_80283FA0(u8 index, u32 first, u32 second, u32 third, u32 fourth) {
    Record* record = &lbl_8033A598[index];
    record->field_AC = first;
    record->field_B4 = second;
    record->field_B0 = third;
    record->field_B8 = fourth;
}
