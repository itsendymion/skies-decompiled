typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct RouteRecord {
    u8 pad_00[0x38];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u32 angle_x;
    u32 angle_y;
    u32 angle_z;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
} RouteRecord;

extern u8 field_script_state[];
extern f32 lbl_8034C1E0;
extern f32 lbl_8034C1F4;
extern f32 script_eval_expression(u8 **cursor);
extern void *actor_find_by_id(u32 identifier);
extern RouteRecord *actor_script_target(void *route);

s32 script_cmd_copy_actor_transform(u16 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 identifier;
        RouteRecord *record;
        f32 value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            identifier = 0x7FFFFFFF;
        } else {
            identifier = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        record = actor_find_by_id((u16)identifier);
        if (record == 0) {
            return 0;
        }
        record = actor_script_target(record);

        value = record->position_x;
        *(u32 *)(field_script_state + 0x15A4) = *(u32 *)&value;
        value = record->position_y;
        *(u32 *)(field_script_state + 0x15A8) = *(u32 *)&value;
        value = record->position_z;
        *(u32 *)(field_script_state + 0x15AC) = *(u32 *)&value;
        value = lbl_8034C1F4 * (s32)(u16)record->angle_x;
        *(u32 *)(field_script_state + 0x15B0) = *(u32 *)&value;
        value = lbl_8034C1F4 * (s32)(u16)record->angle_y;
        *(u32 *)(field_script_state + 0x15B4) = *(u32 *)&value;
        value = lbl_8034C1F4 * (s32)(u16)record->angle_z;
        *(u32 *)(field_script_state + 0x15B8) = *(u32 *)&value;
        value = record->scale_x;
        *(u32 *)(field_script_state + 0x15BC) = *(u32 *)&value;
        value = record->scale_y;
        *(u32 *)(field_script_state + 0x15C0) = *(u32 *)&value;
        value = record->scale_z;
        *(u32 *)(field_script_state + 0x15C4) = *(u32 *)&value;
    }

    if ((flags & 8) != 0) {
        return 1;
    }
    return 0;
}
