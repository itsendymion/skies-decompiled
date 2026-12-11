typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RenderCameraSetDefaultsState {
    float values[6];
    u16 field_18;
    u16 field_1A;
    u32 field_1C;
} RenderCameraSetDefaultsState;

extern const float lbl_8034CF90;
extern const float lbl_8034CF94;

void render_camera_set_defaults(RenderCameraSetDefaultsState *state) {
    state->values[0] = lbl_8034CF90;
    state->values[1] = lbl_8034CF90;
    state->values[2] = lbl_8034CF90;
    state->values[3] = lbl_8034CF90;
    state->values[4] = lbl_8034CF90;
    state->values[5] = lbl_8034CF94;
    state->field_18 = 0;
    state->field_1A = 0x2AAA;
    state->field_1C = 1;
}
