typedef signed int s32;
typedef unsigned int u32;

extern s32 battle_two_pass_state[];

/* Selects pass counter % 2, writes that pass's size words into render-context
   words 7 and 8, reports whether it is the first pass, and returns the pass's
   draw flag (all set up by battle_two_pass_reset). */
s32 battle_two_pass_fill_sizes(s32 *out, s32 *isFirst) {
    s32 *state = battle_two_pass_state;
    s32 value = state[1];
    s32 sign = (s32)((u32)value >> 31);
    /* Signed counter % 2. */
    s32 index = ((value & 1) ^ sign) - sign;

    out[7] = state[4 + index * 2];
    out[8] = state[5 + index * 2];
    *isFirst = index == 0;
    return state[2 + index];
}
