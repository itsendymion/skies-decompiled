typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct VertexSetAdvanceWaveState {
    u8 pad_00[2];
    s16 field_02;
    u8 pad_04[0x18];
    float field_1C;
    float field_20;
    float field_24;
    u8 pad_28[0x24];
    void* field_4C;
} VertexSetAdvanceWaveState;

extern const float lbl_8034BF44;

extern void vertex_set_move_along_waves(float* value, void* resource, s16 index, float position);

void vertex_set_advance_wave(VertexSetAdvanceWaveState* state) {
    float position;
    float scale;
    s32 wraps;

    state->field_1C += state->field_20;
    position = state->field_1C;
    scale = state->field_24;
    wraps = (s32)(position * scale / lbl_8034BF44);
    if (wraps != 0) {
        state->field_1C = position - lbl_8034BF44 * wraps / scale;
    }

    vertex_set_move_along_waves(&state->field_24, state->field_4C, state->field_02, state->field_1C);
}
