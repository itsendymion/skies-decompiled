typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

/* scene_lights record layout; accepted scene_light_set_numbered fills record index + 3 and copies it to index + 8. */
typedef struct CameraRecord {
    u8 pad_00[4];
    u32 enabled;
    f32 x0, y0, z0;
    f32 x1, y1;
    f32 z1, x2, y2;
} CameraRecord;

/* One interpolation key; `duration` is the time to reach the next key. */
typedef struct TrackKey {
    f32 x0, y0, z0;
    f32 z1, x2, y2;
    u32 duration;
    f32 x1, y1;
} TrackKey;

/*
 * Track slots 0 and 2 are parsed by script_cmd_camera_track0 and script_cmd_camera_track2; the
 * selectable tracks handled here start at slot 3.
 */
typedef struct TrackGlobals {
    u8 pad_000[0xC68];
    s32 enabled[7];
    u16 count[8];
    s32 elapsed[7];
    s32 total[7];
    TrackKey keys[7][8];
} TrackGlobals;

extern TrackGlobals field_script_state;
extern f32 lbl_8034C1E0;
extern CameraRecord scene_lights[];
extern f32 script_eval_expression(u8 **cursor);
extern void scene_light_set_numbered(s32 track, s32 identifier, f32 x0, f32 y0, f32 z0,
                        f32 x1, f32 y1, f32 z1, f32 x2, f32 y2);

/* Reads an integer script operand; the sentinel word means "unbounded". */
static inline s32 read_int_operand(u8 **cursor, f32 sentinel) {
    if (sentinel == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s16 script_cmd_camera_track_select(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 track;
        s32 index;
        s32 count;
        s32 total;
        f32 sentinel;

        {
            u32 *header = (u32 *)cursor;
            cursor = (u8 *)(header + 1);
            count = *header + 1;
        }
        track = read_int_operand(&cursor, lbl_8034C1E0);
        sentinel = lbl_8034C1E0;
        field_script_state.elapsed[track + 3] = 0;
        field_script_state.count[track + 3] = count;

        /* Key 0 starts from the track's current record values. */
        field_script_state.keys[track + 3][0].z1 = scene_lights[track + 8].z1;
        field_script_state.keys[track + 3][0].x2 = scene_lights[track + 8].x2;
        field_script_state.keys[track + 3][0].y2 = scene_lights[track + 8].y2;
        field_script_state.keys[track + 3][0].x1 = scene_lights[track + 8].x1;
        field_script_state.keys[track + 3][0].y1 = scene_lights[track + 8].y1;
        field_script_state.keys[track + 3][0].x0 = scene_lights[track + 8].x0;
        field_script_state.keys[track + 3][0].y0 = scene_lights[track + 8].y0;
        field_script_state.keys[track + 3][0].z0 = scene_lights[track + 8].z0;
        total = 0;
        index = 0;
        while (index < count - 1) {
            field_script_state.keys[track + 3][index + 1].x0 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index + 1].y0 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index + 1].z0 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index + 1].x1 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index + 1].y1 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index + 1].z1 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index + 1].x2 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index + 1].y2 = script_eval_expression(&cursor);
            field_script_state.keys[track + 3][index].duration =
                read_int_operand(&cursor, sentinel);
            total += field_script_state.keys[track + 3][index].duration;
            index++;
        }

        /* Close the sequence with the first duration, then include it in the total. */
        field_script_state.keys[track + 3][count - 1].duration =
            field_script_state.keys[track + 3][0].duration;
        total += field_script_state.keys[track + 3][0].duration;
        field_script_state.total[track + 3] = total;
        state->cursor = (u32)cursor;
        if (field_script_state.keys[track + 3][0].duration == 0) {
            field_script_state.enabled[track + 3] = 0;
            field_script_state.count[track + 3] = 0;
            scene_light_set_numbered(track, 1, field_script_state.keys[track + 3][1].x0,
                        field_script_state.keys[track + 3][1].y0,
                        field_script_state.keys[track + 3][1].z0,
                        field_script_state.keys[track + 3][1].x1,
                        field_script_state.keys[track + 3][1].y1,
                        field_script_state.keys[track + 3][1].z1,
                        field_script_state.keys[track + 3][1].x2,
                        field_script_state.keys[track + 3][1].y2);
        } else {
            field_script_state.enabled[track + 3] = 1;
        }
    }
    return (s16)((masked_flags >> 3) & 1);
}
