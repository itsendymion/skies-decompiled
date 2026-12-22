typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowTaskStepNode {
    struct MessageWindowTaskStepNode *next_00;
    u32 *resource_04;
} MessageWindowTaskStepNode;

typedef struct MessageWindowTaskStepState {
    u16 field_00;
    s16 field_02;
    f32 field_04;
    f32 field_08;
    u32 field_0C;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    u8 pad_18[0x18];
    s16 field_30;
    s16 field_32;
    u8 pad_34[2];
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    s16 field_3C;
    s16 field_3E;
    MessageWindowTaskStepNode *head_40;
    MessageWindowTaskStepNode *tail_44;
    u32 color_48;
    f32 field_4C;
    f32 field_50;
    u16 field_54;
    u8 field_56;
} MessageWindowTaskStepState;

typedef struct MessageWindowTaskStepObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x06];
    f32 field_20;
    MessageWindowTaskStepState *child_24;
} MessageWindowTaskStepObject;

extern const f32 lbl_80349C88;
extern const f32 lbl_80349C8C;
extern const f32 lbl_80349C90;
extern const f32 lbl_80349CE8;
extern const f32 lbl_80349D00;
extern const char message_window_task_step_text[];
extern MessageWindowTaskStepState *message_window_to_draw;
extern s16 dialog_window_state;
extern MessageWindowTaskStepState *field_record_find_lowest(s32 kind, s32 id);
extern s32 message_window_take_posted(MessageWindowTaskStepState *state, void *record);
extern s16 message_window_drop_shown_nodes(MessageWindowTaskStepState *state, s32 amount);
extern void message_window_free_nodes(MessageWindowTaskStepState *state);
extern u16 message_window_show_up_to(MessageWindowTaskStepState *state, s16 count);
extern s32 message_window_state_move_selection(MessageWindowTaskStepState *state);
extern s32 message_window_state_wait(MessageWindowTaskStepState *state);
extern s32 message_window_state_reveal_text(MessageWindowTaskStepState *state);
extern int message_window_reset_state(MessageWindowTaskStepState *state);
extern void arena_free_list0_clone(void *resource);
extern void *text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_style_set_scales(f32 arg0, f32 arg1);

/* Dialog task state step: 0/0xFE initialise (message_window_reset_state), 1 bind the message
   record, 2 and 7 fade the window in/out over field_14/field_16 frames, 3/4/6
   run message_window_state_reveal_text/fn_8010D12C/fn_8010CF78, 5 steps the line counter, 8 draws
   the Shift-JIS debug message "message window cannot finish!! add an end
   code", and any other state frees the linked resources and the dialog. The
   state is mirrored to dialog_window_state. */
void message_window_task_step(MessageWindowTaskStepObject *object)
{
    MessageWindowTaskStepState *state = object->child_24;
    s32 result;
    MessageWindowTaskStepNode *node;
    MessageWindowTaskStepNode *current;
    u32 *resource;

    switch (object->state_19) {
    case 0:
    case 0xFE:
        result = message_window_reset_state(state);
        object->state_19 = (u8)result;
        object->field_20 = lbl_80349CE8;
        break;
    case 1:
        message_window_to_draw = state;
        {
            void *record = field_record_find_lowest(5, 0);

            if (record != 0) {
                if ((s8)message_window_take_posted(state, record) < 0) {
                    result = 1;
                } else {
                    state->field_00 |= 3;
                    result = 2;
                }
            } else {
                result = 1;
            }
        }
        object->state_19 = (u8)result;
        break;
    case 2:
        if (state->field_14 != 0) {
            state->field_04 += lbl_80349C8C / state->field_14;
            if (lbl_80349C8C <= state->field_04) {
                state->field_04 = lbl_80349C8C;
                if ((state->field_00 & 0x10) == 0) {
                    result = 3;
                } else {
                    result = 6;
                }
            } else {
                result = 2;
            }
        } else {
            state->field_04 = lbl_80349C8C;
            result = 3;
        }
        message_window_to_draw = state;
        object->state_19 = (u8)result;
        break;
    case 3:
        result = message_window_state_reveal_text(state);
        object->state_19 = (u8)result;
        break;
    case 4:
        result = message_window_state_wait(state);
        object->state_19 = (u8)result;
        break;
    case 5:
    {
        s16 count;

        state->field_08 -= lbl_80349D00;
        result = 5;
        if (lbl_80349C88 > state->field_08) {
            count = state->field_38;
            state->field_38 -= message_window_drop_shown_nodes(state, count);
            state->field_00 &= (u16)~0x20;
            state->field_00 |= 2;
            if (state->field_38 == 0) {
                while (message_window_show_up_to(state, (s16)(state->field_38 + 1)) != 0) {
                    state->field_38++;
                }
            }
            switch (state->field_02) {
            case 0:
                state->field_02 = 1;
                break;
            case 1:
                state->field_02 = 1;
                break;
            default:
                break;
            }
            state->field_08 = lbl_80349C8C;
            result = 3;
        }
        message_window_to_draw = state;
        object->state_19 = (u8)result;
        break;
    }
    case 6:
        result = message_window_state_move_selection(state);
        object->state_19 = (u8)result;
        break;
    case 7:
        if (state->field_16 != 0) {
            state->field_04 -= lbl_80349C8C / state->field_16;
            if (lbl_80349C88 >= state->field_04) {
                message_window_free_nodes(state);
                result = 1;
            } else {
                result = 7;
            }
        } else {
            message_window_free_nodes(state);
            result = 1;
        }
        message_window_to_draw = state;
        object->state_19 = (u8)result;
        break;
    case 8:
    {
        text_style_set_scales(lbl_80349C8C, lbl_80349C90);
        {
            s16 x = state->field_10;
            s16 y = state->field_12;

            text_queue_at_position(x, y, message_window_task_step_text);
        }
        text_style_set_scales(lbl_80349C8C, lbl_80349C8C);
        object->state_19 = 8;
        break;
    }
    default:
        if (state->field_3E != 0) {
            node = state->head_40;
            while (node != 0) {
                current = node;
                node = current->next_00;
                resource = current->resource_04;
                if (resource != 0 && *resource == 1) {
                    *resource = 2;
                }
                arena_free_list0_clone(current);
            }
            state->field_3E = 0;
            state->tail_44 = 0;
            state->head_40 = 0;
        }
        arena_free_list0_clone(state);
        object->child_24 = 0;
        object->flags_18 |= 0x40;
        break;
    }

    dialog_window_state = object->state_19;
}
