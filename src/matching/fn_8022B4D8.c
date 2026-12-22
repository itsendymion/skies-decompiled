typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct StorageState2CardErrorController {
    u8 pad_00[0x08];
    u32 flags_08;
} StorageState2CardErrorController;

typedef struct StorageState2CardErrorDescriptor {
    s32 state_00;
    u8 pad_04[0x04];
    s32 field_08;
    s32 input_state_0C;
    s32 field_10;
    s32 field_14;
    u8 pad_18[0x04];
    s32 field_1C;
} StorageState2CardErrorDescriptor;

typedef enum StorageState2CardErrorText {
    FN8022B4D8_TEXT_INPUT_1 = 0x10,
    FN8022B4D8_TEXT_DEFAULT = 0x11,
    FN8022B4D8_TEXT_INVALID = 0x7FFFFFFF
} StorageState2CardErrorText;

extern void *storage_messages[];
extern StorageState2CardErrorController *pad_record_table[];

extern s32 memory_card_poll_both_slots(void *arg0);
extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);

void storage_state2_card_error(StorageState2CardErrorDescriptor *descriptor) {
    s32 *state;
    s32 y;

    state = &descriptor->input_state_0C;
    *state = memory_card_poll_both_slots(&descriptor->field_10);

    if (*state == 0 || *state == 7) {
        descriptor->state_00 = 1;
        return;
    }

    if (*state == 2) {
        descriptor->state_00 = 3;
        descriptor->field_14 = 1;
        return;
    }

    if (descriptor->field_1C == 0) {
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            descriptor->field_1C = 3;
            descriptor->field_08 = 0;
            return;
        }
    }

    switch (descriptor->input_state_0C) {
    case 3:
        text_queue_at_position(0x18, 0xf8, storage_messages[3 + descriptor->field_10]);
        y = 0x140;
        break;
    case 4:
        text_queue_at_position(0x18, 0xf8, storage_messages[5 + descriptor->field_10]);
        y = 0x140;
        break;
    case 5:
        text_queue_at_position(0x18, 0xf8, storage_messages[7 + descriptor->field_10]);
        y = 0x140;
        break;
    case 6:
        text_queue_at_position(0x18, 0x98, storage_messages[9 + descriptor->field_10]);
        y = 0xe0;
        break;
    default:
        text_queue_at_position(0x18, 0xf8, storage_messages[2]);
        y = 0x128;
        break;
    }

    text_queue_at_position(0x18, y, storage_messages[0xe]);
    y += 0x48;

    if (descriptor->input_state_0C == 6) {
        text_queue_at_position(0x18, y, storage_messages[0xd]);
        y += 0x48;
    }

    text_queue_at_position(0x18, y,
                storage_messages[descriptor->input_state_0C == 1
                                 ? FN8022B4D8_TEXT_INPUT_1
                                 : FN8022B4D8_TEXT_DEFAULT]);
}
