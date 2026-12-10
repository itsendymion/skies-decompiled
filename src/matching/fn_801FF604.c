typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern u8 *field_index_spawned_object(u16 identifier);
extern u8 *actor_find_by_id(u16 identifier);
extern void script_prerequisite_queue(u16 identifier);

s32 script_notify_record_actors(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)state->cursor;
        s32 identifier;
        u8 *record;

        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            identifier = 0x7FFFFFFF;
        } else {
            identifier = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        record = field_index_spawned_object((u16)identifier);
        if (record != 0) {
            s32 end;
            s32 offset;
            s32 index;
            u8 *member;
            s32 *list;

            member = *(u8 **)(record + 0x24);
            index = 1;
            offset = 4;
            list = *(s32 **)(*(u8 **)(member + 0x1C8) + 0x10);
            end = list[0] - 1;

            while (index < end) {
                s32 raw_identifier;
                u16 member_identifier;
                u8 *resolved;

                list = *(s32 **)(*(u8 **)(member + 0x1C8) + 0x10);
                if (list[0] > index) {
                    list = (s32 *)((u8 *)list + offset);
                    raw_identifier = list[1];
                } else {
                    raw_identifier = 0;
                }
                member_identifier = (u16)raw_identifier;
                resolved = actor_find_by_id(member_identifier);
                if (resolved != 0 && *(u8 *)(resolved + 0x26C) == 1) {
                    script_prerequisite_queue(member_identifier);
                }
                offset += 8;
                index += 2;
            }
        }
    }
    return 0;
}
