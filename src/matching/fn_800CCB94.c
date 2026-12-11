typedef unsigned int u32;
typedef signed short s16;

typedef struct FieldRecordFindMatchingRecord {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    u32 value_0C;
} FieldRecordFindMatchingRecord;

typedef struct FieldRecordFindMatchingTable {
    FieldRecordFindMatchingRecord *records_00;
    u32 value_04;
    s16 value_08;
    s16 count_0A;
    s16 value_0C;
    s16 value_0E;
} FieldRecordFindMatchingTable;

typedef int (*Fn800CCB94Predicate)(
    FieldRecordFindMatchingRecord *record, void *context);

extern FieldRecordFindMatchingTable field_message_queue;
extern int field_record_scan_count;

FieldRecordFindMatchingRecord *field_record_find_matching(
    Fn800CCB94Predicate predicate, void *context) {
    FieldRecordFindMatchingRecord *record;
    FieldRecordFindMatchingRecord *result = 0;
    u32 bestValue = 0xFFFF;

    if (predicate != 0 && context != 0) {
        FieldRecordFindMatchingTable *table = &field_message_queue;

        field_record_scan_count = 0;
        record = table->records_00;

        while (field_record_scan_count < table->count_0A) {
            if (predicate(record, context) != 0) {
                u32 value = record->value_08 & 0xFFFF;

                if (value <= bestValue) {
                    result = record;
                    bestValue = value;
                }
            }

            field_record_scan_count++;
            record++;
        }
    }

    return result;
}
