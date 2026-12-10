typedef unsigned char u8;

typedef struct Record {
    u8 field_00;
    u8 active_01;
} Record;

extern void fn_8027A5B4(Record* record);

void fn_8027A820(Record* record) {
    record->active_01 = 0;
    fn_8027A5B4(record);
}
