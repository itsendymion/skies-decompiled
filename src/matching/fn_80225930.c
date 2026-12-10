typedef unsigned char u8;
typedef short s16;

typedef struct Record {
    u8 pad_00[0x24];
    s16 field_24;
    s16 field_26;
    s16 field_28;
    s16 field_2A;
    s16 field_2C;
    s16 field_2E;
    s16 field_30;
} Record;

void ground_probe_state_init(s16 first, s16 second, Record* record) {
    record->field_26 = 0;
    record->field_24 = 0;
    record->field_2A = second;
    record->field_28 = first;
    record->field_2E = -1;
    record->field_2C = -1;
    record->field_30 = 0;
}
