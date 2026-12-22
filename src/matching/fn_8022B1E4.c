typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct StorageState5FormatCompletedController {
    u8 pad_00[0x08];
    u32 flags_08;
} StorageState5FormatCompletedController;

typedef struct StorageState5FormatCompletedDescriptor {
    u8 pad_00[0x08];
    s32 field_08;
    u8 pad_0C[0x10];
    s32 field_1C;
} StorageState5FormatCompletedDescriptor;

extern void* storage_messages[];
extern StorageState5FormatCompletedController* pad_record_table[];

extern void text_queue_at_position(s32 arg0, s32 arg1, void* arg2);

/* Storage state 5: "Formatting completed"; on A, fade out with result 0. */
void storage_state5_format_completed(StorageState5FormatCompletedDescriptor* descriptor) {
    text_queue_at_position(0x18, 0xF8, storage_messages[0x17]);

    if (descriptor->field_1C == 0) {
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) { /* A pressed */
            descriptor->field_1C = 3; /* fade phase 3: fade out */
            descriptor->field_08 = 0;
        }
    }
}
