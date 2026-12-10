typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct RenderModeState {
    u16 enabled;
    u16 mode;
    u16 update;
    char pad_6[0x4A];
} RenderModeState;

extern RenderModeState render_state_current;

void fn_80251B04(u8 enabled, u32 mode, u8 update);

void render_set_depth_test(s32 enabled, s32 mode, s32 update) {
    RenderModeState *state = &render_state_current;

    state->enabled = enabled;
    state->mode = mode;
    state->update = update;
    fn_80251B04(enabled, mode, update);
}
