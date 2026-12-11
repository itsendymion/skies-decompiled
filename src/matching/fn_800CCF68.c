typedef unsigned int u32;

typedef struct FieldRecordRemoveByKindRecord {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0C;
} FieldRecordRemoveByKindRecord;

typedef struct FieldRecordRemoveByKindTable {
    FieldRecordRemoveByKindRecord *records_00;
    u32 value_04;
    short value_08;
    short count_0A;
    short value_0C;
    short value_0E;
} FieldRecordRemoveByKindTable;

extern FieldRecordRemoveByKindTable field_message_queue;

int field_record_remove_by_kind(u32 value) {
    FieldRecordRemoveByKindRecord *record;
    int count = field_message_queue.count_0A;

    for (record = field_message_queue.records_00; count > 0;
         record++, count--) {
        if (value == record->value_00) {
            int remaining = --count;

            while (remaining-- > 0) {
                FieldRecordRemoveByKindRecord *source = record + 1;

                *record = *source;
                record = source;
            }

            field_message_queue.count_0A = field_message_queue.count_0A - 1;
            field_message_queue.value_0E =
                field_message_queue.count_0A + field_message_queue.value_0C;
            return 1;
        }
    }

    return 0;
}
