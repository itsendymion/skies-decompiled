typedef unsigned int u32;
typedef signed short s16;

typedef struct Fn800CC9ECRecord {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    u32 value_0C;
} Fn800CC9ECRecord;

typedef struct Fn800CC9ECTable {
    Fn800CC9ECRecord *records_00;
    u32 value_04;
    s16 value_08;
    s16 count_0A;
    s16 value_0C;
    s16 value_0E;
} Fn800CC9ECTable;

extern Fn800CC9ECTable field_message_queue;
extern int field_record_scan_count;

Fn800CC9ECRecord *field_record_find_lowest_from(u32 kind, u32 id, u32 minimum) {
    Fn800CC9ECRecord *record;
    Fn800CC9ECRecord *result = 0;
    u32 bestValue = 0xFFFF;
    s16 count;

    field_record_scan_count = 0;
    count = field_message_queue.count_0A;

    for (record = field_message_queue.records_00;
         field_record_scan_count < count;
         record++) {
        if (kind == record->kind_00 && id == record->id_04) {
            u32 value = record->value_08 & 0xFFFF;

            if (value >= minimum && value <= bestValue) {
                result = record;
                bestValue = value;
            }
        }

        field_record_scan_count++;
    }

    return result;
}
