typedef unsigned char u8;
typedef unsigned short u16;

typedef struct State {
    u8 pad[0x1C];
    u8 *cursor;
} State;

extern const float lbl_8034C1A0;
extern const float lbl_8034C1A4;
extern const float lbl_8034C1A8;
extern const float lbl_8034C1AC;
extern const float lbl_8034C1B0;

extern float script_eval_expression(u8 **cursor);
extern void *screen_transition_start_wave(signed char kind, signed char flagged, float depth, float x, float y, float time, float first);
extern void screen_transition_start_grid(int mode, signed char variant, float depth, float x, float y, float time,
                        float z);

int script_cmd_screen_transition(unsigned int flags, State *state)
{
    u16 flag_bits = flags;
    u8 *cursor;
    int value;
    signed char kind;
    signed char variant;
    unsigned int duration;
    float second;
    float third;
    float first;
    float time;

    if (flags & 1) {
        cursor = state->cursor + 4;
        if (lbl_8034C1A0 == *(float *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (int)script_eval_expression(&cursor);
        }
        kind = (signed char)value;
        if (lbl_8034C1A0 == *(float *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (int)script_eval_expression(&cursor);
        }
        first = value;
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        if (lbl_8034C1A0 == *(float *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (int)script_eval_expression(&cursor);
        }
        duration = value;
        if (lbl_8034C1A0 == *(float *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (int)script_eval_expression(&cursor);
        }
        variant = (signed char)value;
        if (duration == 0x7fffffff) {
            switch (kind) {
            case 0:
            case 1:
            case 2:
            case 3:
                time = lbl_8034C1A4;
                break;
            default:
                time = lbl_8034C1A8;
                break;
            }
        } else {
            time = duration;
        }
        if (variant == 0x7fffffff) {
            variant = 0;
        }
        state->cursor = cursor;
        switch (kind) {
        case 0:
        case 1:
        case 2:
        case 3:
            screen_transition_start_wave(kind, variant, lbl_8034C1AC, second, third, time, first);
            break;
        case 4:
        case 5:
            screen_transition_start_grid(4, variant, lbl_8034C1AC, lbl_8034C1B0, third, time, lbl_8034C1B0);
            break;
        }
    }
    return (short)((flag_bits >> 3) & 1);
}
