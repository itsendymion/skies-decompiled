typedef signed short s16;
typedef unsigned char u8;

typedef struct AngleTripleSetStepsState {
    u8 pad_00[0x44];
    int current;
    u8 pad_48[0x20];
    int step;
    u8 pad_6C[0xA4];
    int target;
} AngleTripleSetStepsState;

void angle_triple_set_steps(AngleTripleSetStepsState *state, int value) {
    int step;
    AngleTripleSetStepsState *primary;
    AngleTripleSetStepsState *secondary;
    unsigned int i;
    s16 divisor;

    if (state == 0) {
        return;
    }
    if (value <= 0) {
        value = 1;
    }
    primary = state;
    secondary = state;
    divisor = (s16)value;

    for (i = 0; i < 3; i++) {
        s16 delta = (s16)(primary->target - primary->current);

        primary->step = (s16)(delta / divisor);
        if (primary->step == 0 && delta != 0) {
            step = 0;

            if (state != 0 && i < 3) {
                delta = (s16)(secondary->target - secondary->current);
                if (delta < 0) {
                    step = -0xB6;
                } else if (delta > 0) {
                    step = 0xB6;
                }
            }
            primary->step = step;
        }
        primary = (AngleTripleSetStepsState *)((u8 *)primary + 4);
        secondary = (AngleTripleSetStepsState *)((u8 *)secondary + 4);
    }
}
