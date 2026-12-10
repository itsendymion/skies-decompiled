typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
} Vector;

typedef struct Components {
    s32 upper;
    s32 middle;
    s32 masked;
} Components;

extern f32 lbl_8034C248;
extern f32 script_eval_expression(u8 **cursor);
extern void minimap_destination_set(const Vector *vector, const Components *components);

/* Script opcode 0xEC (script_opcode_table handler): read a float vector and three optional
 * integers (defaults 0xFF, 0, 0) and publish them through minimap_destination_set. */
s32 script_cmd_ec_vector_and_bytes(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    s32 value;
    Vector vector;
    Components components;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        vector.x = script_eval_expression(&cursor);
        vector.y = script_eval_expression(&cursor);
        vector.z = script_eval_expression(&cursor);

        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        components.upper = value;

        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        components.middle = value;

        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        components.masked = value;

        state->cursor_1C = (u32)cursor;
        if (components.upper == 0x7FFFFFFF) {
            /* Missing first component defaults to 0xFF, the others to 0. */
            components.upper = 0xFF;
        }
        if (components.middle == 0x7FFFFFFF) {
            components.middle = 0;
        }
        if (components.masked == 0x7FFFFFFF) {
            components.masked = 0;
        }
        minimap_destination_set(&vector, &components);
    }

    /* One-shot command: the parse call returns 0, so no record is inserted. */
    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
