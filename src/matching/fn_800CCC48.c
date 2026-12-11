typedef unsigned int u32;
typedef signed short s16;

typedef struct FieldRecordFindFirstRecord {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    u32 value_0C;
} FieldRecordFindFirstRecord;

typedef struct FieldRecordFindFirstTable {
    FieldRecordFindFirstRecord *records_00;
    u32 value_04;
    s16 value_08;
    s16 count_0A;
    s16 value_0C;
    s16 value_0E;
} FieldRecordFindFirstTable;

extern FieldRecordFindFirstTable field_message_queue;
extern int field_record_scan_count;

FieldRecordFindFirstRecord *field_record_find_first(u32 kind, u32 id) {
    FieldRecordFindFirstRecord *record = field_message_queue.records_00;

    field_record_scan_count = 0;

    while (field_record_scan_count < field_message_queue.count_0A) {
        if (kind == record->kind_00 && id == record->id_04) {
            return record;
        }

        field_record_scan_count++;
        record++;
    }

    return 0;
}
