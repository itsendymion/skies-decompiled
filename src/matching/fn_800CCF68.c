typedef unsigned int u32;

typedef struct Fn800CCF68Record {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0C;
} Fn800CCF68Record;

typedef struct Fn800CCF68Table {
    Fn800CCF68Record *records_00;
    u32 value_04;
    short value_08;
    short count_0A;
    short value_0C;
    short value_0E;
} Fn800CCF68Table;

extern Fn800CCF68Table field_message_queue;

int field_record_remove_by_kind(u32 value) {
    Fn800CCF68Record *record;
    int count = field_message_queue.count_0A;

    for (record = field_message_queue.records_00; count > 0;
         record++, count--) {
        if (value == record->value_00) {
            int remaining = --count;

            while (remaining-- > 0) {
                Fn800CCF68Record *source = record + 1;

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
