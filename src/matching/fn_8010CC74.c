typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowDrawRuntime {
    char pad_00[0x84];
    u32 flags_84;
} MessageWindowDrawRuntime;

typedef struct MessageWindowDrawObject {
    u16 flags_00;
    char pad_02[0x02];
    f32 value_04;
    f32 scale_08;
    char pad_0C[0x04];
    s16 x_10;
    s16 y_12;
    char pad_14[0x08];
    s16 current_1C;
    s16 target_1E;
    char pad_20[0x08];
    f32 phase_28;
    f32 velocity_2C;
    s16 x_offset_30;
    s16 y_offset_32;
    char pad_34[0x04];
    s16 active_38;
    char pad_3A[0x06];
    void *field_40;
    char pad_44[0x10];
    s16 count_54;
    u8 text_56[1];
} MessageWindowDrawObject;

typedef struct MessageWindowDrawContext {
    u32 words[10];
} MessageWindowDrawContext;

typedef struct MessageWindowDrawNode {
    u32 color_00;
    char pad_04[0x08];
    f32 alpha_0C;
} MessageWindowDrawNode;

extern MessageWindowDrawRuntime event_flag_bits;
extern MessageWindowDrawObject *message_window_to_draw;
extern void draw_context_copy_current(MessageWindowDrawContext *context);
extern void draw_context_push(MessageWindowDrawContext *context);
extern void draw_context_pop(s32 arg0);
extern void message_window_draw_continue_marker(MessageWindowDrawObject *object, f32 value);
extern void message_window_draw_backdrop(MessageWindowDrawObject *object, f32 value);
extern void message_window_draw_text(f32 value, s16 x, s16 y, void *data, s16 index);
extern MessageWindowDrawNode *text_queue_at_position(s16 x, s16 y, const u8 *text);
extern void message_window_draw_selection_bar(MessageWindowDrawObject *object, f32 value);

extern const f32 lbl_80349C88;
extern const f32 lbl_80349C8C;
extern const f32 lbl_80349C94;
extern const f32 lbl_80349CF4;
extern const f32 lbl_80349CF8;
extern const f32 lbl_80349CFC;
extern const f32 lbl_80349CB8;

s32 message_window_draw(void) {
    MessageWindowDrawObject *object;
    MessageWindowDrawContext context;
    MessageWindowDrawNode *node;
    f32 value;
    f32 factor;

    s32 result = 0;
    if ((object = message_window_to_draw) == 0) {
        goto done;
    }
    draw_context_copy_current(&context);
    context.words[0] &= 0xFFFFEBFF;
    context.words[9] = 0;
    draw_context_push(&context);
    message_window_to_draw = 0;

    if (((event_flag_bits.flags_84 >> 29) & 1) != 0) {
        if ((object->flags_00 & 1) != 0 &&
            (event_flag_bits.flags_84 & 0x40000000) == 0) {
            message_window_draw_continue_marker(object, object->value_04);
            result = 1;
        }
    } else {
        if ((object->flags_00 & 1) != 0) {
            message_window_draw_backdrop(object, object->value_04);
            message_window_draw_continue_marker(object, object->value_04);
            result = 1;
        }

        if ((object->flags_00 & 2) != 0) {
            factor = object->value_04 * object->scale_08;
            if (object->active_38 != 0) {
                message_window_draw_text(factor,
                            (s16)(object->x_10 + object->x_offset_30),
                            (s16)(object->y_12 + object->y_offset_32),
                            object->field_40, object->active_38);
            }
            result = 1;
        }

        if ((object->flags_00 & 4) != 0) {
            value = object->value_04;
            if (lbl_80349C88 >= value) {
                goto text_done;
            }
            if (object->count_54 == 0) {
                goto text_done;
            }
            node = text_queue_at_position((s16)(object->x_10 - 0x18),
                               (s16)(object->y_12 - 0x18), object->text_56);
            if (node != 0) {
                node->alpha_0C = lbl_80349CB8;
                node->color_00 = 0xFFC0C0C0;
                *(u8 *)&node->color_00 = (u8)(lbl_80349C94 * value);
            }
    text_done:
            result = 1;
        }

    }

    if ((object->flags_00 & 0x10) != 0) {
        if (object->target_1E != object->current_1C) {
            object->target_1E = object->current_1C;
            object->phase_28 = lbl_80349CF4;
            object->velocity_2C = lbl_80349CF8;
        } else {
            object->phase_28 += object->velocity_2C;
            if (lbl_80349C88 > object->velocity_2C) {
                if (lbl_80349CF4 > object->phase_28) {
                    object->phase_28 = lbl_80349CF4;
                    object->velocity_2C = lbl_80349CF8;
                }
            } else if (lbl_80349C8C < object->phase_28) {
                object->phase_28 = lbl_80349C8C;
                object->velocity_2C = lbl_80349CFC;
            }
        }
        message_window_draw_selection_bar(object, object->phase_28);
        result = 1;
    }

    draw_context_pop(0);
done:
    return result;
}
