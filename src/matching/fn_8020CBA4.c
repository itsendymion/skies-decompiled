typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct RuntimeState {
    u8 pad_00[0x20];
    s32 field_20;
    u8 pad_24[0x24];
    s32 field_48;
    s32 field_4C;
} RuntimeState;

typedef struct Object {
    u8 pad_00[0x44];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
} Object;

typedef struct RouteData {
    u8 pad_00[0x7C];
    u32 field_7C;
    u8 pad_80[0x08];
    u32 field_88;
    u8 pad_8C[0x08];
    u32 field_94;
} RouteData;

typedef struct RuntimeGlobal {
    u8 pad_00[0x187A];
    s16 depth_187A;
    u32 return_cursors[32];
} RuntimeGlobal;

extern u32 event_flag_bits[];
extern RuntimeState live_camera;
extern RouteData award_item_script_template;
extern RuntimeGlobal field_script_state;
extern char fixed_item_award_format[];
extern char script_award_message_text[];

extern f32 script_eval_expression(u8 **cursor);
extern void *item_data_row(s16 value);
extern void inventory_add_item(s16 value);
extern Object *actor_find_by_id(u16 identifier);
extern void sound_effect_start_keep(u32 first, u32 second, u32 third, u32 fourth);
extern void script_prerequisite_queue(u32 value);
extern s32 script_object_queue_tag0a(u32 identifier, const f32 *position,
                        u32 field_28, u32 field_2C, u32 field_30,
                        s32 amount);
extern s32 script_object_queue_tag03(u32 identifier, u32 field_1C);
extern s32 script_object_queue_tag13(u32 identifier, u32 field_1C, u32 field_20,
                       s32 amount);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void script_message_show_text(char *string);

static inline s32 flag_set(u32 word, u16 slot)
{
    s32 owned = event_flag_bits[word] & (1 << (slot & 0x1F));

    return owned != 0;
}

s32 script_cmd_award_fixed_item(u32 flags, ParserState *state)
{
    u8 *cursor;
    s32 object_id;
    s32 first;
    s32 second;
    Object *object;
    f32 values[3];
    u32 index;
    u32 bit;
    u32 word;
    int owned;
    f32 converted;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;
        cursor += 4;
        if (3.4028235e+38f == *(f32 *)cursor) {
            cursor += 4;
            first = 0x7FFFFFFF;
        } else {
            first = (s32)script_eval_expression(&cursor);
        }
        if (3.4028235e+38f == *(f32 *)cursor) {
            cursor += 4;
            second = 0x7FFFFFFF;
        } else {
            second = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;

        sound_effect_start_keep(0, 1, 0xB, 1);
        index = (u32)(second + 0xA00);
        word = index >> 5;
        bit = 1 << (index & 0x1F);
        owned = flag_set(word, index);
        if (owned == 1) {
            return 0;
        }

        /* Retail leaves object_id unset for any other selector. */
        switch (first) {
        case 0:
            object_id = 0x121;
            break;
        case 1:
            object_id = 0x103;
            break;
        case 2:
            object_id = 0x122;
            break;
        }

        event_flag_bits[word] |= bit;
        script_prerequisite_queue(0xFFFF);

        values[1] = 0.005493164f * (f32)live_camera.field_20;
        values[2] = 0.0f;
        values[0] = 0.0f;
        script_object_queue_tag0a(0xFFFF, values, 5, 2, 0x7FFFFFFF, 200);
        script_object_queue_tag03(0xFFFF, 3);
        script_object_queue_tag13(0xFFFF, 0x32, 0x7FFFFFFF, 0x64);

        object = actor_find_by_id(0xFFFF);
        converted = 0.005493164f * (f32)object->field_44;
        award_item_script_template.field_7C = *(u32 *)&converted;
        converted = 0.005493164f * (f32)object->field_48;
        award_item_script_template.field_88 = *(u32 *)&converted;
        converted = 0.005493164f * (f32)object->field_4C;
        award_item_script_template.field_94 = *(u32 *)&converted;
        fn_8025CB24(script_award_message_text, fixed_item_award_format, item_data_row(object_id));
        script_message_show_text(script_award_message_text);
        inventory_add_item(object_id);
        field_script_state.return_cursors[++field_script_state.depth_187A] = (u32)state->cursor_1C;
        state->cursor_1C = (u8 *)&award_item_script_template;
    }
    return 0;
}
