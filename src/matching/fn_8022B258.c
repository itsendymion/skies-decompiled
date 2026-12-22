typedef signed int s32;
typedef unsigned char u8;

typedef struct StorageState4FormattingDescriptor {
    s32 state_00;
    u8 pad_04[0x08];
    s32 field_0C;
    s32 field_10;
} StorageState4FormattingDescriptor;

extern void* storage_messages[];
extern s32 card_write_in_progress;

extern s32 memory_card_format_step(s32 arg0, s32* arg1);
extern void menu_sound_play(s32 arg0);
extern void text_queue_at_position(s32 arg0, s32 arg1, void* arg2);

/* Storage state 4: show "Now formatting..." and step the format state
 * machine; success goes to state 5, failure to state 6. */
void storage_state4_formatting(StorageState4FormattingDescriptor* descriptor) {
    s32 status;

    text_queue_at_position(0x18, 0xF8, storage_messages[0x14 + descriptor->field_10]);
    text_queue_at_position(0x18, 0x128, storage_messages[0x16]);

    if (memory_card_format_step(descriptor->field_10, &status) != 0) {
        if (status == 0) {
            menu_sound_play(0x14);
            descriptor->state_00 = 5;
        } else {
            if (status == -3) { /* card removed: status 1 (absent) */
                descriptor->field_0C = 1;
            }
            menu_sound_play(3);
            descriptor->state_00 = 6;
        }

        card_write_in_progress = 0; /* allow reset again */
    }
}
