typedef unsigned int u32;
typedef signed short s16;

typedef struct FieldRecordFindMatchingBelowRecord {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    u32 value_0C;
} FieldRecordFindMatchingBelowRecord;

typedef struct FieldRecordFindMatchingBelowTable {
    FieldRecordFindMatchingBelowRecord *records_00;
    u32 value_04;
    s16 value_08;
    s16 count_0A;
    s16 value_0C;
    s16 value_0E;
} FieldRecordFindMatchingBelowTable;

typedef int (*Fn800CCAE4Predicate)(
    FieldRecordFindMatchingBelowRecord *record, void *context);

extern FieldRecordFindMatchingBelowTable field_message_queue;
extern int field_record_scan_count;

FieldRecordFindMatchingBelowRecord *field_record_find_matching_below(
    Fn800CCAE4Predicate predicate, void *context, u32 maximum) {
    FieldRecordFindMatchingBelowRecord *record;
    FieldRecordFindMatchingBelowRecord *result = 0;

    if (predicate != 0 && context != 0) {
        FieldRecordFindMatchingBelowTable *table = &field_message_queue;

        field_record_scan_count = 0;
        record = table->records_00;

        while (field_record_scan_count < table->count_0A) {
            if (predicate(record, context) != 0) {
                u32 value = record->value_08 & 0xFFFF;

                if (value <= maximum) {
                    result = record;
                    maximum = value;
                }
            }

            field_record_scan_count++;
            record++;
        }
    }

    return result;
}
