typedef unsigned int u32;
typedef signed short s16;

typedef struct FieldMessageQueueAllocateRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} FieldMessageQueueAllocateRecord;

typedef struct FieldMessageQueueAllocateTable {
    FieldMessageQueueAllocateRecord *records_00;
    FieldMessageQueueAllocateRecord *pending_records_04;
    s16 capacity_08;
    s16 write_index_0A;
    s16 pending_count_0C;
    s16 end_index_0E;
} FieldMessageQueueAllocateTable;

extern FieldMessageQueueAllocateTable field_message_queue;
extern FieldMessageQueueAllocateRecord *arena_allocate_counted_list0(int count, u32 size);

void field_message_queue_allocate(int capacity) {
    field_message_queue.records_00 =
        arena_allocate_counted_list0((s16)capacity * 2, sizeof(FieldMessageQueueAllocateRecord));

    if (field_message_queue.records_00 != 0) {
        field_message_queue.capacity_08 = capacity;
        field_message_queue.pending_records_04 =
            &field_message_queue.records_00[(s16)capacity];
    } else {
        field_message_queue.capacity_08 = 0;
    }

    field_message_queue.write_index_0A = 0;
    field_message_queue.pending_count_0C = 0;
    field_message_queue.end_index_0E = 0;
}
