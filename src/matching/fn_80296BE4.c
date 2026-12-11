typedef unsigned short u16;
typedef float f32;

typedef struct RenderSetLodControlsState {
    char pad_0[6];
    u16 field_6;
    u16 field_8;
    u16 field_a;
    char pad_c[8];
    f32 field_14;
} RenderSetLodControlsState;

extern RenderSetLodControlsState render_state_current;

void render_set_lod_controls(u16 arg0, u16 arg1, u16 arg2, f32 arg3) {
    RenderSetLodControlsState *state = &render_state_current;

    state->field_14 = arg3;
    state->field_6 = arg0;
    state->field_8 = arg1;
    state->field_a = arg2;
}
