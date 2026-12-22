typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdGrantPickupState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ScriptCmdGrantPickupState;

typedef struct ScriptCmdGrantPickupGlobal {
    u8 pad_0000[0x15C8];
    s32 field_15C8;
    u8 pad_15CC[0x2AE];
    s16 count_187A;
    u32 stack_187C[1];
} ScriptCmdGrantPickupGlobal;

typedef struct ScriptCmdGrantPickupVec {
    f32 x;
    f32 y;
    f32 z;
} ScriptCmdGrantPickupVec;

extern char script_messages_constants[];
extern u8 game_progress[];
extern ScriptCmdGrantPickupGlobal field_script_state;
extern u32 event_flag_bits[];
extern u8 live_camera[];
extern char script_award_message_text[];
extern const f32 lbl_8034C248;
extern const f32 lbl_8034C250;
extern const f32 lbl_8034C284;
extern const f32 lbl_8034C288;
__declspec(section ".sdata2") extern const char script_cmd_grant_pickup_format[];
__declspec(section ".sdata2") extern const char pickup_item_amount_format[];
__declspec(section ".sdata2") extern const char pickup_other_amount_format[];

extern f32 script_eval_expression(u8 **cursor);
extern s8 inventory_owned_count(s16 item);
extern const char *item_data_row(s16 item);
extern void inventory_add_item(s16 item);
extern s32 fn_8025CB24(char *destination, const char *format, ...);
extern void script_message_show_text(char *text);
extern void script_object_queue_tag12(u32 identifier, s32 a, s32 b, s32 c);
extern void script_object_queue_tag20(f32 value, u32 identifier, s32 a, s32 b, s32 c, s32 d);
extern s32 script_object_queue_tag0a(u32 identifier, const ScriptCmdGrantPickupVec *position,
                       u32 first, u32 second, u32 third, s32 amount);
extern void script_object_queue_tag03(u32 identifier, s32 a);
extern void script_object_queue_tag13(u32 identifier, s32 a, s32 b, s32 c);

static inline s32 flag_set(u32 word, u32 slot)
{
    s32 owned = event_flag_bits[word] & (1 << (slot & 0x1F));
    return owned != 0;
}

s32 script_cmd_grant_pickup(u32 flags, ScriptCmdGrantPickupState *state)
{
    char *message_base;
    char amount[24];
    char text[24];
    ScriptCmdGrantPickupVec position;
    u8 *cursor;
    s32 value;
    s32 first;
    u32 count;
    u32 second;
    u32 word;
    s32 owned;
    s32 enough;
    s32 gain;
    s32 i;
    f32 height;

    message_base = script_messages_constants;
    if (flags & 1) {
        cursor = (u8 *)state->cursor_1C;
        cursor += 4;
        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = (u16)value;

        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = (u16)value;
        state->cursor_1C = (u32)cursor;

        if (first < 0x200) {
            count = inventory_owned_count((s16)first);
            fn_8025CB24(amount, script_cmd_grant_pickup_format, 1);
            fn_8025CB24(text, pickup_item_amount_format, amount);
        } else {
            fn_8025CB24(amount, script_cmd_grant_pickup_format, 1);
            fn_8025CB24(text, pickup_other_amount_format, amount);
            count = *(u32 *)(game_progress + 0x34C);
        }

        word = second >> 5;
        field_script_state.field_15C8 = 1;
        owned = flag_set(word, second);
        if (owned == 1) {
            script_object_queue_tag12(0xFFFF, 1, 0, 100);
            script_object_queue_tag20(lbl_8034C284, 0xFFFF, 1, 0x7FFFFFFF, 100, 1);
            if (first < 0x200) {
                fn_8025CB24(script_award_message_text, message_base + 0xD40, item_data_row((s16)first), text);
            } else {
                fn_8025CB24(script_award_message_text, message_base + 0xD78, text);
            }
            script_message_show_text(script_award_message_text);
            field_script_state.stack_187C[++field_script_state.count_187A] = state->cursor_1C;
            state->cursor_1C = (u32)(message_base + 0xC04);
        } else {
            enough = 0;
            if (first < 0x200) {
                if (count < 99) {
                    enough = 1;
                }
            } else if (count < 99999999) {
                enough = 1;
            }
            if (enough) {
                if (first < 0x200) {
                    if (count + 1 > 99) {
                        gain = 99 - count;
                    } else {
                        gain = 1;
                    }
                } else {
                    if (count + 1 > 99999999) {
                        gain = 99999999 - count;
                    } else {
                        gain = 1;
                    }
                }
                if (first < 0x200) {
                    fn_8025CB24(script_award_message_text, message_base + 0xDA8, item_data_row((s16)first), text);
                } else {
                    fn_8025CB24(script_award_message_text, message_base + 0xDC8, text);
                }
                script_message_show_text(script_award_message_text);
                event_flag_bits[word] |= 1 << (second & 0x1F);
                if (first < 0x200) {
                    for (i = 0; i < gain; i++) {
                        inventory_add_item(first);
                    }
                } else {
                    *(u32 *)(game_progress + 0x34C) += gain;
                }
                script_object_queue_tag12(0xFFFF, 1, 0, 100);
                height = lbl_8034C288 * (f32)*(s32 *)(live_camera + 0x20);
                position.x = position.z = lbl_8034C250;
                position.y = height;
                script_object_queue_tag0a(0xFFFF, &position, 5, 2, 0x7FFFFFFF, 200);
                script_object_queue_tag03(0xFFFF, 1);
                script_object_queue_tag13(0xFFFF, 0x32, 0x7FFFFFFF, 100);
            } else {
                script_object_queue_tag12(0xFFFF, 1, 0, 100);
                if (first < 0x200) {
                    fn_8025CB24(script_award_message_text, message_base + 0xDE4, item_data_row((s16)first), text);
                } else {
                    fn_8025CB24(script_award_message_text, message_base + 0xE20, text);
                }
                script_message_show_text(script_award_message_text);
            }
            field_script_state.stack_187C[++field_script_state.count_187A] = state->cursor_1C;
            state->cursor_1C = (u32)(message_base + 0xC04);
        }
    }
    return 0;
}
