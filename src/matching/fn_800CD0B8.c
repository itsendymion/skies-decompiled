typedef unsigned int u32;
typedef signed short s16;

typedef struct FieldMessagePostRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} FieldMessagePostRecord;

typedef struct FieldMessagePostTable {
    FieldMessagePostRecord *records_00;
    u32 value_04;
    s16 capacity_08;
    s16 write_index_0A;
    s16 base_index_0C;
    s16 end_index_0E;
} FieldMessagePostTable;

extern FieldMessagePostTable field_message_queue;

int field_message_post(u32 field0, u32 field4, u32 field8, u32 fieldC) {
    if (field_message_queue.end_index_0E < field_message_queue.capacity_08) {
        FieldMessagePostRecord *record =
            &field_message_queue.records_00[field_message_queue.write_index_0A];

        record->field_00 = field0;
        record->field_04 = field4;
        record->field_08 = field8;
        record->field_0C = fieldC;
        field_message_queue.write_index_0A++;
        field_message_queue.end_index_0E =
            field_message_queue.write_index_0A + field_message_queue.base_index_0C;
        return 1;
    }

    return 0;
}
