typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern const f32 lbl_8034C1E0;
extern u32 event_flag_bits[];
extern u8 game_progress[];
extern f32 script_eval_expression(u8 **cursor);
extern s32 party_member_has_learned(u8 *member, s8 skill);

/* Script command: set event flag `flag` when party member `member` knows
 * `skill`, else clear it. Member 6 means "any of the four active party slots"
 * (flag cleared first, then set by each slot whose member knows the skill). */
s32 script_cmd_flag_from_skill(u32 flags, ParserState *state)
{
    u8 *cursor;
    s32 member;
    s32 skill;
    s32 flag;
    u8 *slot;
    u8 *members;
    s32 mask;
    s32 i;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            member = 0x7FFFFFFF;
        } else {
            member = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            skill = 0x7FFFFFFF;
        } else {
            skill = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            flag = 0x7FFFFFFF;
        } else {
            flag = (s32)script_eval_expression(&cursor);
        }

        state->cursor_1C = cursor;
        if (member == 6) {
            event_flag_bits[(u32)flag >> 5] &= ~(mask = 1 << (flag & 31));
            members = game_progress;
            slot = members;
            for (i = 0; i < 4; i++) {
                if (party_member_has_learned(members + (s8)slot[0x328] * 0x5C, skill) != 0) {
                    event_flag_bits[(u32)flag >> 5] |= mask;
                }
                slot++;
            }
        } else if (party_member_has_learned(game_progress + member * 0x5C, skill) != 0) {
            event_flag_bits[(u32)flag >> 5] |= 1 << (flag & 31);
        } else {
            event_flag_bits[(u32)flag >> 5] &= ~(1 << (flag & 31));
        }
    }

    return 0;
}
