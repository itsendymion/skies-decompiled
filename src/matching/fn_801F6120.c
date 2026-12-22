/* script_eval_expression script expression evaluator ("scptAnarize"). 0 differ (GC/1.3, -use_lmw_stmw on). */
typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptVariables {
    u8 pad_0000[0x1544];
    s32 values_1544[0x4C];
    f32 values_1674[1];
} ScriptVariables;

typedef struct ScriptSettings {
    u8 pad_0000[0xB];
    s8 value_000B;
    u8 pad_000C[0x18 - 0xC];
    s16 value_0018;
    u8 pad_001A[0x74 - 0x1A];
    s16 value_0074;
    u8 pad_0076[0xD0 - 0x76];
    s16 value_00D0;
    u8 pad_00D2[0x12C - 0xD2];
    s16 value_012C;
    u8 pad_012E[0x188 - 0x12E];
    s16 value_0188;
    u8 pad_018A[0x1E4 - 0x18A];
    s16 value_01E4;
    u8 pad_01E6[0x348 - 0x1E6];
    s16 value_0348;
    u8 pad_034A[2];
    s32 value_034C;
} ScriptSettings;

extern ScriptSettings game_progress;
extern ScriptVariables field_script_state;
extern u32 event_flag_bits[];
extern u8 script_byte_variables[];
extern char script_stack_message[];
extern const f32 lbl_8034C168;
extern const f32 lbl_8034C170;
extern const f32 lbl_8034C174;

extern void words_clear_block(void *buffer, u32 size);
extern void debug_print_compiled_out(char *format, ...);

static inline int check_stack(int depth)
{
    if ((u32)depth >= 31) {
        debug_print_compiled_out(script_stack_message);
    }
    return depth;
}

f32 script_eval_expression(u8 **cursor)
{
    f32 values[32];
    u8 tags[32];
    int top;
    f32 result;
    u32 left16;
    s16 depth = 0;
    u32 token;
    u32 index;

    if (lbl_8034C168 == *(f32 *)*cursor || lbl_8034C170 == *(f32 *)*cursor) {
        result = *(f32 *)*cursor;
        *cursor += 4;
        return result;
    }
    if (*(u32 *)*cursor == 0x7FFFFFFF || *(u32 *)*cursor == 0x7FFFFFFE) {
        *cursor += 4;
        return lbl_8034C168;
    }
    words_clear_block(tags, 32);
    while (*(u32 *)*cursor != 0x1D) {
        top = check_stack(depth);
        token = *(u32 *)*cursor;
        switch (token) {
        case 0:
            if (tags[top - 2] == 1 || tags[top - 1] == 1) {
                left16 = (u16)(u32)values[top - 2];
                result = left16 < (u32)(u16)(u32)values[top - 1];
            } else {
                result = values[top - 2] < values[top - 1];
            }
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 1:
            if (tags[top - 2] == 1 || tags[top - 1] == 1) {
                left16 = (u16)(u32)values[top - 2];
                result = left16 <= (u32)(u16)(u32)values[top - 1];
            } else {
                result = values[top - 2] <= values[top - 1];
            }
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 2:
            if (tags[top - 2] == 1 || tags[top - 1] == 1) {
                left16 = (u16)(u32)values[top - 2];
                result = left16 > (u32)(u16)(u32)values[top - 1];
            } else {
                result = values[top - 2] > values[top - 1];
            }
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 3:
            if (tags[top - 2] == 1 || tags[top - 1] == 1) {
                left16 = (u16)(u32)values[top - 2];
                result = left16 >= (u32)(u16)(u32)values[top - 1];
            } else {
                result = values[top - 2] >= values[top - 1];
            }
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 4:
            if (tags[top - 2] == 1 || tags[top - 1] == 1) {
                left16 = (u16)(u32)values[top - 2];
                result = left16 == (u32)(u16)(u32)values[top - 1];
            } else {
                result = values[top - 2] == values[top - 1];
            }
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 5:
            if (tags[top - 2] == 1 || tags[top - 1] == 1) {
                left16 = (u16)(u32)values[top - 2];
                result = left16 != (u32)(u16)(u32)values[top - 1];
            } else {
                result = values[top - 2] != values[top - 1];
            }
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 6:
        case 16:
            result = (u32)values[top - 2] & (u32)values[top - 1];
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 7:
        case 17:
            result = (u32)values[top - 2] | (u32)values[top - 1];
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 8:
            values[top - 2] = values[top - 2] && values[top - 1];
            tags[top - 2] = 0;
            depth--;
            break;
        case 9:
            values[top - 2] = values[top - 2] || values[top - 1];
            tags[top - 2] = 0;
            depth--;
            break;
        case 10:
            values[top - 2] = values[top - 1];
            tags[top - 2] = 0;
            break;
        case 11:
        case 18:
            tags[top - 2] = 0;
            values[top - 2] = values[top - 2] * values[top - 1];
            depth--;
            break;
        case 12:
        case 19:
            tags[top - 2] = 0;
            values[top - 2] = values[top - 2] / values[top - 1];
            depth--;
            break;
        case 13:
        case 20:
            result = (u32)values[top - 2] % (u32)values[top - 1];
            tags[top - 2] = 0;
            values[top - 2] = result;
            depth--;
            break;
        case 14:
        case 21:
            tags[top - 2] = 0;
            values[top - 2] = values[top - 2] + values[top - 1];
            depth--;
            break;
        case 15:
        case 22:
            tags[top - 2] = 0;
            values[top - 2] = values[top - 2] - values[top - 1];
            depth--;
            break;
        default:
            if (token >= 0x50000000) {
                tags[depth] = 0;
                index = *(u32 *)*cursor & 0xFFFFFF;
                switch (index) {
                case 0x18:
                case 0x19:
                case 0x1A:
                case 0x1B:
                case 0x1C:
                case 0x1D:
                case 0x1E:
                case 0x1F:
                case 0x20:
                    values[depth++] = *(f32 *)&field_script_state.values_1544[index];
                    break;
                case 0:
                    values[depth++] = game_progress.value_034C;
                    break;
                case 1:
                    values[depth++] = game_progress.value_0348;
                    break;
                case 2:
                    values[depth++] = game_progress.value_0018;
                    break;
                case 3:
                    values[depth++] = game_progress.value_0074;
                    break;
                case 4:
                    values[depth++] = game_progress.value_00D0;
                    break;
                case 5:
                    values[depth++] = game_progress.value_012C;
                    break;
                case 6:
                    values[depth++] = game_progress.value_0188;
                    break;
                case 7:
                    values[depth++] = game_progress.value_01E4;
                    break;
                case 74:
                    values[depth++] = game_progress.value_000B;
                    break;
                case 0xF:
                    tags[depth] = 1;
                default:
                    values[depth++] = field_script_state.values_1544[*(u32 *)*cursor & 0xFFFFFF];
                    break;
                }
            } else if (token >= 0x40000000) {
                tags[depth] = 0;
                values[depth++] = field_script_state.values_1674[*(u32 *)*cursor & 0xFFFFFF];
            } else if (token >= 0x20000000) {
                tags[depth] = 0;
                token = *(u32 *)*cursor;
                values[depth++] = (event_flag_bits[(token & 0xFFFFFF) >> 5] & (1U << (token & 31))) != 0;
            } else if (token >= 0x10000000) {
                tags[depth] = 0;
                values[depth++] = script_byte_variables[*(u32 *)*cursor & 0xFFFFFF];
            } else if (token >= 0x08000000) {
                tags[depth] = 0;
                values[depth++] = (f32)(s16)((token >> 8) & 0xFFFF) + (f32)(token & 0xFF) / lbl_8034C174;
            } else if (token >= 0x04000000) {
                *cursor += 4;
                tags[depth] = 0;
                values[depth++] = *(f32 *)*cursor;
            }
            break;
        }
        *cursor += 4;
    }
    if (*(u32 *)*cursor == 0x1D) {
        *cursor += 4;
    }
    return values[0];
}
