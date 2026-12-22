typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct StorageState6FormatFailedController {
    u8 pad_00[0x08];
    u32 flags_08;
} StorageState6FormatFailedController;

typedef struct StorageState6FormatFailedDescriptor {
    s32 state_00;
    u8 pad_04[0x08];
    s32 input_state_0C;
    u8 pad_10[0x0C];
    s32 field_1C;
} StorageState6FormatFailedDescriptor;

extern void* storage_messages[];
extern StorageState6FormatFailedController* pad_record_table[];

extern s32 memory_card_poll_both_slots(void* arg0);
extern void memory_card_reset_poll_state(void);
extern void text_queue_at_position(s32 arg0, s32 arg1, void* arg2);

/* Storage state 6: "Formatting failed"; on A, re-poll the cards and go to
 * state 1 (ok), 3 (format prompt) or 2 (error). */
void storage_state6_format_failed(StorageState6FormatFailedDescriptor* descriptor) {
    text_queue_at_position(0x18, 0xF8, storage_messages[0x18]); /* "Formatting failed..." */

    if (descriptor->field_1C == 0) { /* fade phase idle */
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) { /* A pressed */
            memory_card_reset_poll_state();
            descriptor->input_state_0C = memory_card_poll_both_slots(&descriptor->pad_10);

            switch (descriptor->input_state_0C) {
                case 0:
                    descriptor->state_00 = 1;
                    break;
                case 2:
                case 3:
                    descriptor->state_00 = 3;
                    break;
                default:
                    descriptor->state_00 = 2;
                    break;
            }
        }
    }
}
