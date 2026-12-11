typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MessageWindowStateWaitController {
    char pad_00[0x08];
    u32 flags_08;
} MessageWindowStateWaitController;

typedef struct MessageWindowStateWaitRuntime {
    char pad_00[0x84];
    u32 flags_84;
} MessageWindowStateWaitRuntime;

typedef struct MessageWindowStateWaitObject {
    u16 flags_00;
    char pad_02[0x18];
    s16 field_1A;
    char pad_1C[0x1C];
    s16 field_38;
} MessageWindowStateWaitObject;

extern MessageWindowStateWaitController *pad_record_table[];
extern MessageWindowStateWaitRuntime event_flag_bits;
extern MessageWindowStateWaitObject *message_window_to_draw;
extern s32 active_pad_index;
extern void message_window_show_up_to(MessageWindowStateWaitObject *object, s16 value);
extern void sound_effect_play(s32 arg0, s32 arg1, s32 arg2);

/*
 * Dialog state 4 (message_window_task_step): wait for a timer or a confirm input and return
 * the next dialog state (4 = stay, 5 = next lines, 7 = close, 8 = missing end
 * code); always records the dialog in message_window_to_draw.
 */
s32 message_window_state_wait(MessageWindowStateWaitObject *object)
{
    s32 result = 4;

    /* Timed advance to the next entry. */
    if ((object->flags_00 & 0x10) != 0) {
        object->field_1A--;
        if (object->field_1A <= 0) {
            object->field_38++;
            message_window_show_up_to(object, object->field_38);
            object->flags_00 &= (u16)~0x10;

            if ((object->flags_00 & 0x80) != 0) {
                result = 7;
            } else if ((object->flags_00 & 0x200) != 0) {
                result = 5;
            } else {
                result = 8;
            }
        }
    } else {
        if ((object->flags_00 & 0x40) == 0) {
            /* Confirm button (0x100, medium) or runtime flag 0x40000000. */
            if ((pad_record_table[active_pad_index]->flags_08 & 0x100) == 0 &&
                (event_flag_bits.flags_84 & 0x40000000) == 0) {
                goto done;
            }

            if ((object->flags_00 & 0x80) != 0) {
                result = 7;
            } else if ((object->flags_00 & 0x200) != 0) {
                result = 5;
            } else {
                result = 8;
            }

            object->flags_00 &= (u16)~0x1008;
            /* Confirm sound. */
            sound_effect_play(1, 1, 1);
        } else {
            object->field_1A--;
            if (object->field_1A <= 0) {
                result = 5;
                object->flags_00 &= (u16)~0x40;
            }
        }
    }

done:
    message_window_to_draw = object;
    return result;
}
