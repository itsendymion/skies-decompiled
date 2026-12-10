typedef unsigned short u16;
typedef signed int s32;

typedef struct RuntimeModeState {
    unsigned char reserved_00[0x1E];
    u16 mode_1E;
    u16 mode_20;
    unsigned char reserved_22[0x26];
    s32 selection_48;
} RuntimeModeState;

extern RuntimeModeState render_state_current;

void render_set_mirrored_wrap(s32 mode)
{
    RuntimeModeState *state = &render_state_current;
    s32 selection = -1;

    state->selection_48 = selection;

    switch (mode) {
    case 0:
        state->mode_1E = 1;
        state->mode_20 = 1;
        break;
    case 0x20000:
        state->mode_20 = 2;
        break;
    case 0x40000:
        state->mode_1E = 2;
        break;
    case 0x60000:
        state->mode_1E = 2;
        state->mode_20 = 2;
        break;
    }
}
