typedef signed short s16;
typedef unsigned char u8;

typedef struct {
    u8 pad_00[0xC];
    float input_0C;
    float value_10;
    float value_14;
    float value_18;
} StatusWindowSetAlphaAndTintState;

extern const float lbl_8034C520;
extern const float lbl_8034C524;
extern const float lbl_8034C528;
extern const float lbl_8034C52C;
extern const float lbl_8034C530;
extern const float lbl_8034C534;

void status_window_set_alpha_and_tint(StatusWindowSetAlphaAndTintState *state, s16 mode, float input)
{
    state->input_0C = input;

    switch (mode) {
    case 1:
        state->value_10 = lbl_8034C520;
        state->value_14 = lbl_8034C524;
        state->value_18 = lbl_8034C524;
        break;
    case 2:
        state->value_10 = lbl_8034C524;
        state->value_14 = lbl_8034C528;
        state->value_18 = lbl_8034C524;
        break;
    case 3:
        state->value_10 = lbl_8034C52C;
        state->value_14 = lbl_8034C530;
        state->value_18 = lbl_8034C528;
        break;
    default:
        state->value_10 = lbl_8034C534;
        state->value_14 = lbl_8034C534;
        state->value_18 = lbl_8034C534;
        break;
    }
}
