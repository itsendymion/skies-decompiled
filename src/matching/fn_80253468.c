typedef unsigned char u8;

typedef struct {
    u8 field_0;
    char pad_1[3];
    int field_4;
    int field_8;
} Fn80253468Record;

void fn_80253468(Fn80253468Record *record, u8 value) {
    record->field_0 = value;
    record->field_4 = 0;
    record->field_8 = -1;
}
