typedef unsigned char u8;

typedef struct {
    u8 field_0;
    char pad_1[3];
    int field_4;
    int field_8;
} Fn80254420Record;

extern int lbl_8031AA2C[];

void fn_80253468(Fn80254420Record *record, u8 value);
void fn_80253480(Fn80254420Record *record);

void fn_80254420(int value) {
    Fn80254420Record record;

    fn_80253468(&record, 2);
    record.field_8 = value;
    lbl_8031AA2C[0] = -1;
    fn_80253480(&record);
}
