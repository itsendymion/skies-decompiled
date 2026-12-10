typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn802258BCRecord {
    u8 pad_00[0x24];
    s16 field_24;
    s16 field_26;
    s16 field_28;
    s16 field_2A;
    s16 field_2C;
    s16 field_2E;
    s16 field_30;
} Fn802258BCRecord;

extern Fn802258BCRecord* arena_allocate_tracked(int size);

Fn802258BCRecord* ground_probe_state_new(int first, int second, int third) {
    Fn802258BCRecord* record = arena_allocate_tracked(0x34);

    if (record != 0) {
        record->field_26 = 0;
        record->field_24 = 0;
        record->field_2A = second;
        record->field_28 = first;
        record->field_2E = -1;
        record->field_2C = -1;
        record->field_30 = third;
    }

    return record;
}
