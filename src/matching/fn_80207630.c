typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct RouteRecord {
    u8 pad_00[0x190];
    f32 field_190;
} RouteRecord;

extern f32 lbl_8034C1E0;
extern f32 lbl_8034C204;
extern f32 script_eval_expression(u8 **cursor);
extern void script_tasks_destroy_kind(u32 identifier, s32 kind);
extern RouteRecord *actor_find_by_id(u16 identifier);
extern s32 actor_has_script_target(RouteRecord *object);
extern RouteRecord *actor_script_target(RouteRecord *object);

s32 script_cmd_reset_routes(u32 flags, ParserState *state)
{
    u8 *cursor;
    u8 *values;
    f32 sentinel;
    s32 i;
    s32 count;
    s32 value;
    u16 identifier;
    RouteRecord *object;
    RouteRecord *route;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;
        i = 0;
        sentinel = lbl_8034C1E0;
        values = (cursor += 4);
        cursor += 4;
        count = *(s32 *)values;

        for (; i < count; i++) {
            if (sentinel == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }

            identifier = (u16)value;
            script_tasks_destroy_kind(identifier, 2);
            object = actor_find_by_id(identifier);
            if (actor_has_script_target(object) == 1) {
                route = actor_script_target(object);
                route->field_190 = lbl_8034C204;
            }
        }
        state->cursor_1C = cursor;
    }

    return 0;
}
