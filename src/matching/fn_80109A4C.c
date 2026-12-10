typedef unsigned short u16;
typedef unsigned int u32;

extern void *field_record_index;
extern u16 field_file_request_id;
extern u32 field_data_registry_count;
extern void *field_data_registry;

extern void *memset(void *destination, int value, unsigned long length);

void field_data_table_reset(void) {
    field_data_registry = 0;
    field_data_registry_count = 0;
    field_file_request_id = 1000;

    if (field_record_index != 0) {
        memset(field_record_index, 0, 0x40000);
    }
}
