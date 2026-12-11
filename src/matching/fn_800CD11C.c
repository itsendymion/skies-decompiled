typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *resource_00;
    u8 pad_04[4];
    u16 value_08;
    u16 value_0A;
    u16 value_0C;
    u16 value_0E;
} FieldRecordTableFreeState;

extern FieldRecordTableFreeState field_message_queue;
extern void arena_free_list0(void *);

void field_record_table_free(void) {
    if (field_message_queue.resource_00 != 0) {
        arena_free_list0(field_message_queue.resource_00);
    }

    field_message_queue.resource_00 = 0;
    field_message_queue.value_0E = 0;
    field_message_queue.value_0C = 0;
    field_message_queue.value_0A = 0;
    field_message_queue.value_08 = 0;
}
