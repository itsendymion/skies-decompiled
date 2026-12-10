typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct Fn8025ECE4State {
    u8 *cursor;
    s32 pending;
} Fn8025ECE4State;

int fn_8025ECE4(Fn8025ECE4State *state, int previous, int mode) {
    switch (mode) {
    case 0: {
        u8 *cursor = state->cursor;
        u32 value = *cursor;

        if ((s8)value == 0) {
            state->pending = 1;
            return -1;
        }

        state->cursor = cursor + 1;
        return value;
    }
    case 1:
        if (state->pending == 0) {
            state->cursor--;
        } else {
            state->pending = 0;
        }
        return previous;
    case 2:
        return state->pending;
    default:
        return 0;
    }
}
