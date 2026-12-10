typedef unsigned int u32;

typedef struct Fn800CCCA4Record {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    u32 value_0C;
} Fn800CCCA4Record;

typedef struct Fn800CCCA4Table {
    Fn800CCCA4Record *records_00;
    u32 value_04;
    short value_08;
    short count_0A;
    short value_0C;
    short value_0E;
} Fn800CCCA4Table;

extern Fn800CCCA4Table field_message_queue;

int field_record_remove(u32 kind, u32 id, u32 value) {
    Fn800CCCA4Record *record;
    int count = field_message_queue.count_0A;

    for (record = field_message_queue.records_00; count > 0;
         record++, count--) {
        if (kind == record->kind_00 && id == record->id_04 &&
            value == record->value_08) {
            int remaining = --count;

            while (remaining-- > 0) {
                Fn800CCCA4Record *source = record + 1;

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
