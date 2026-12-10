typedef unsigned int u32;
typedef signed short s16;

typedef struct Fn800CCC48Record {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    u32 value_0C;
} Fn800CCC48Record;

typedef struct Fn800CCC48Table {
    Fn800CCC48Record *records_00;
    u32 value_04;
    s16 value_08;
    s16 count_0A;
    s16 value_0C;
    s16 value_0E;
} Fn800CCC48Table;

extern Fn800CCC48Table field_message_queue;
extern int field_record_scan_count;

Fn800CCC48Record *field_record_find_first(u32 kind, u32 id) {
    Fn800CCC48Record *record = field_message_queue.records_00;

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
