typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdSpawnOnActorState {
    u8 pad_00[0x1C];
    u32 cursor;
} ScriptCmdSpawnOnActorState;

typedef struct ScriptCmdSpawnOnActorParams {
    u16 id;
    u16 kind;
    s32 value;
    f32 position[3];
    f32 offset[3];
    /* Matching-only: retail reserves 0x10 more stack bytes after the offsets
     * (frame 0x70); this call site never writes them. */
    f32 reserved[4];
} ScriptCmdSpawnOnActorParams;

typedef struct ScriptCmdSpawnOnActorRecord {
    u8 pad_00[0x24];
    void *actor_24;
} ScriptCmdSpawnOnActorRecord;

extern char script_cmd_spawn_on_actor_message[];
extern const f32 lbl_8034C1E0;
extern const f32 lbl_8034C1F0;

extern f32 script_eval_expression(u8 **cursor);
extern ScriptCmdSpawnOnActorRecord *field_index_spawned_object(u32 key);
extern void debug_print_compiled_out(char *format, ...);
extern void pose_link_start(void *root, u32 id, s32 value, f32 *position, s32 *scaled);

s32 script_cmd_spawn_on_actor(u32 flags, ScriptCmdSpawnOnActorState *state)
{
    u8 *cursor;
    s32 scaled[3];
    ScriptCmdSpawnOnActorParams params;
    s32 parsed;
    ScriptCmdSpawnOnActorRecord *record;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor + 4);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            parsed = 0x7FFFFFFF;
        } else {
            parsed = (s32)script_eval_expression(&cursor);
        }
        params.id = parsed;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            parsed = 0x7FFFFFFF;
        } else {
            parsed = (s32)script_eval_expression(&cursor);
        }
        params.value = parsed;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            parsed = 0x7FFFFFFF;
        } else {
            parsed = (s32)script_eval_expression(&cursor);
        }
        params.kind = parsed;

        params.position[0] = script_eval_expression(&cursor);
        params.position[1] = script_eval_expression(&cursor);
        params.position[2] = script_eval_expression(&cursor);
        params.offset[0] = script_eval_expression(&cursor);
        params.offset[1] = script_eval_expression(&cursor);
        params.offset[2] = script_eval_expression(&cursor);
        scaled[0] = (s32)(lbl_8034C1F0 * params.offset[0]);
        scaled[1] = (s32)(lbl_8034C1F0 * params.offset[1]);
        scaled[2] = (s32)(lbl_8034C1F0 * params.offset[2]);
        state->cursor = (u32)cursor;

        record = field_index_spawned_object(params.kind);
        if (record == 0) {
            debug_print_compiled_out(script_cmd_spawn_on_actor_message, params.kind);
        }
        pose_link_start(record->actor_24, params.id, params.value, params.position, scaled);
        return 0;
    }
    return 1;
}
