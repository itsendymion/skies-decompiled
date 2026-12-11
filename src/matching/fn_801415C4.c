typedef signed char s8;
typedef unsigned char u8;

typedef struct ShipCommandColumnCountdownStepState {
    u8 pad_00[2];
    s8 count_02;
} ShipCommandColumnCountdownStepState;

extern void ship_command_column_apply_and_replay(ShipCommandColumnCountdownStepState *state);
extern void sound_effect_play(int arg0, int arg1, int arg2);

void ship_command_column_countdown_step(ShipCommandColumnCountdownStepState *state) {
    if (state != 0 && state->count_02 > 0) {
        state->count_02--;
        ship_command_column_apply_and_replay(state);
        sound_effect_play(15, 1, 7);
    }
}
