typedef unsigned int u32;
typedef signed short s16;

typedef struct Fn800CCAE4Record {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    u32 value_0C;
} Fn800CCAE4Record;

typedef struct Fn800CCAE4Table {
    Fn800CCAE4Record *records_00;
    u32 value_04;
    s16 value_08;
    s16 count_0A;
    s16 value_0C;
    s16 value_0E;
} Fn800CCAE4Table;

typedef int (*Fn800CCAE4Predicate)(
    Fn800CCAE4Record *record, void *context);

extern Fn800CCAE4Table field_message_queue;
extern int field_record_scan_count;

Fn800CCAE4Record *field_record_find_matching_below(
    Fn800CCAE4Predicate predicate, void *context, u32 maximum) {
    Fn800CCAE4Record *record;
    Fn800CCAE4Record *result = 0;

    if (predicate != 0 && context != 0) {
        Fn800CCAE4Table *table = &field_message_queue;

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
