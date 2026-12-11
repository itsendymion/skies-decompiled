typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct MessageWindowStateMoveSelectionController {
    char pad_00[0x08];
    u32 flags_08;
} MessageWindowStateMoveSelectionController;

typedef struct MessageWindowStateMoveSelectionInput {
    char pad_00[0x02];
    s8 field_02;
    s8 field_03;
    char pad_04[0x08];
} MessageWindowStateMoveSelectionInput;

typedef struct MessageWindowStateMoveSelectionRecord {
    char pad_00[0x08];
    s32 field_08;
} MessageWindowStateMoveSelectionRecord;

typedef struct MessageWindowStateMoveSelectionObj {
    char pad_00[0x1A];
    s16 field_1A;
    s16 field_1C;
    s16 field_1E;
    s16 field_20;
    s16 field_22;
    MessageWindowStateMoveSelectionRecord *field_24;
    char pad_28[0x38 - 0x28];
    s16 field_38;
    char pad_3A[0x40 - 0x3A];
    void *field_40;
} MessageWindowStateMoveSelectionObj;

extern MessageWindowStateMoveSelectionInput pad_button_hold_frames[];
extern MessageWindowStateMoveSelectionController *pad_record_table[];
extern MessageWindowStateMoveSelectionObj *message_window_to_draw;
extern s32 active_pad_index;
extern void message_window_highlight_line(void *arg0, s32 arg1, s32 arg2);
extern void sound_effect_play(s32 arg0, s32 arg1, s32 arg2);

s32 message_window_state_move_selection(MessageWindowStateMoveSelectionObj *arg0) {
    s32 result = 6;
    s32 index;
    u32 flags;

    if ((pad_record_table[active_pad_index]->flags_08 & 0xC) != 0 && arg0->field_22 != 0) {
        arg0->field_22 = 1;
    }

    if (arg0->field_22 <= 0) {
        index = active_pad_index;
        flags = pad_record_table[index]->flags_08;
        if ((flags & 0xC) != 0 || pad_button_hold_frames[index].field_03 > 0xF ||
            pad_button_hold_frames[index].field_02 > 0xF) {
            if ((flags & 8) != 0 || pad_button_hold_frames[index].field_03 > 0xF) {
                arg0->field_1C--;
                if (arg0->field_1C < 0) {
                    arg0->field_1C = arg0->field_20 - 1;
                }
            } else {
                arg0->field_1C++;
                if (arg0->field_20 <= arg0->field_1C) {
                    arg0->field_1C = 0;
                }
            }

            message_window_highlight_line(arg0->field_40, arg0->field_1C, arg0->field_38);
            arg0->field_24->field_08 = arg0->field_1C;
            sound_effect_play(1, 1, 0);
        }

        if ((pad_record_table[active_pad_index]->flags_08 & 0x100) != 0) {
            arg0->field_1A = 2;
            result = 4;
            sound_effect_play(1, 1, 2);
        }
    } else {
        arg0->field_22--;
    }

    message_window_to_draw = arg0;
    return result;
}
