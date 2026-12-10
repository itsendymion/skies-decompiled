typedef unsigned int u32;
typedef signed short s16;

typedef struct Fn800CD16CRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} Fn800CD16CRecord;

typedef struct Fn800CD16CTable {
    Fn800CD16CRecord *records_00;
    Fn800CD16CRecord *pending_records_04;
    s16 capacity_08;
    s16 write_index_0A;
    s16 pending_count_0C;
    s16 end_index_0E;
} Fn800CD16CTable;

extern Fn800CD16CTable field_message_queue;

void field_message_merge_pending(void) {
    int count = field_message_queue.pending_count_0C;

    if ((s16)count != 0) {
        Fn800CD16CRecord *destination =
            &field_message_queue.records_00[field_message_queue.write_index_0A];
        Fn800CD16CRecord *source = field_message_queue.pending_records_04;
        int remaining = count;

        do {
            *destination = *source;
            source++;
            destination++;
        } while (--remaining > 0);

        field_message_queue.write_index_0A +=
            field_message_queue.pending_count_0C;
        field_message_queue.pending_count_0C = 0;
        field_message_queue.end_index_0E =
            field_message_queue.write_index_0A;
    }
}
