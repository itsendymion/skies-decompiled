typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct StorageState3FormatPromptController {
    u8 pad_00[0x08];
    u32 flags_08;
} StorageState3FormatPromptController;

typedef struct StorageState3FormatPromptDescriptor {
    s32 state_00;
    u8 pad_04[0x04];
    s32 field_08;
    s32 input_state_0C;
    s32 field_10;
    s32 field_14;
    u8 pad_18[0x04];
    s32 field_1C;
} StorageState3FormatPromptDescriptor;

extern void* storage_messages[];
extern StorageState3FormatPromptController* pad_record_table[];
extern s32 card_write_in_progress;

extern void memory_card_reset_format_state(void);
extern s32 memory_card_poll_both_slots(void* arg0);
extern void menu_sound_play(s32 arg0);
extern void text_queue_at_position(s32 arg0, s32 arg1, void* arg2);
extern void text_style_set_colour(s32 arg0);

/* Storage state 3: format prompt with a Yes/No cursor (+0x14: 0 = Yes,
 * 1 = No). Yes starts formatting (state 4); No fades out with result 0. */
void storage_state3_format_prompt(StorageState3FormatPromptDescriptor* descriptor) {
    s32 input;
    s32 color;
    u32 flags;

    text_queue_at_position(0x18, 0xB0, storage_messages[0xB + descriptor->field_10]);
    text_queue_at_position(0x18, 0xF8, storage_messages[0xF]);
    text_queue_at_position(0x18, 0x140, storage_messages[0x13]);

    /* selected answer white, the other grey */
    color = 0xFF808080;
    if (descriptor->field_14 == 0) {
        color = -1;
    }
    text_style_set_colour(color);

    text_queue_at_position(0xE0, 0x188, storage_messages[0]);

    color = 0xFF808080;
    if (descriptor->field_14 == 1) {
        color = -1;
    }
    text_style_set_colour(color);

    text_queue_at_position(0x158, 0x188, storage_messages[1]);

    if (descriptor->field_1C == 0) {
        descriptor->input_state_0C = memory_card_poll_both_slots(&descriptor->field_10);
        input = descriptor->input_state_0C;

        if (input == 2) { /* card still needs formatting */
            flags = pad_record_table[0]->flags_08;

            /* left while on No, or right while on Yes: move the cursor */
            if (((flags & 1) != 0 && descriptor->field_14 == 1) ||
                ((flags & 2) != 0 && descriptor->field_14 == 0)) {
                menu_sound_play(0);
                descriptor->field_14 = descriptor->field_14 == 0;
            } else if ((flags & 0x100) != 0) { /* A */
                menu_sound_play(2);
                if (descriptor->field_14 == 0) {
                    card_write_in_progress = 1; /* defers reset while formatting */
                    memory_card_reset_format_state();
                    descriptor->state_00 = 4;
                } else {
                    descriptor->field_1C = 3;
                    descriptor->field_08 = 0;
                }
            }
        } else if (input == 0) {
            descriptor->state_00 = 1;
        } else {
            descriptor->state_00 = 2;
        }
    }
}
