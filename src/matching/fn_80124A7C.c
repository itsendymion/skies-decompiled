typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipSelectorEventBobStepState {
    u8 pad_00[0x50];
    f32 field_50;
    u8 pad_54[0x04];
    f32 field_58;
    u8 pad_5C[0x5C];
    f32 field_B8;
    u8 pad_BC[0xD0];
    f32 field_18C;
} ShipSelectorEventBobStepState;

typedef struct ShipSelectorEventBobStepEvent {
    u8 pad_00[0x05];
    s8 state_05;
    u8 pad_06[0x2A];
    s16 count_30;
} ShipSelectorEventBobStepEvent;

extern const f32 lbl_8034A19C;
extern const f32 lbl_8034A1B0;
extern const f32 lbl_8034A1B4;
extern const f32 lbl_8034A1B8;

void ship_selector_event_bob_step(ShipSelectorEventBobStepState *state, ShipSelectorEventBobStepEvent *event, s32 mode) {
    s16 period;
    f32 value;

    if (mode != 0) {
        event->count_30++;
        if (lbl_8034A19C == state->field_18C) {
            event->count_30 = 0;
        }

        if (event->state_05 == 0) {
            value = lbl_8034A19C;
            if (mode == 1) {
                period = 0x28;
                if (event->count_30 >= 0x50) {
                    event->count_30 = 0;
                }
            } else {
                period = 0x3C;
                if (event->count_30 >= 0x78) {
                    event->count_30 = 0;
                }
            }

            if (event->count_30 / period == 0) {
                value -= lbl_8034A1B0 * event->count_30;
            } else {
                value = -(lbl_8034A1B0 * period);
                value += lbl_8034A1B0 * (event->count_30 - period);
            }

            state->field_50 += value;
            state->field_58 += value;
        }

        if (event->state_05 == 4) {
            state->field_B8 -= lbl_8034A1B4 * event->count_30;
        }

        if (event->state_05 == 1) {
            state->field_B8 -= lbl_8034A1B8;
            state->field_B8 -= lbl_8034A1B4 * event->count_30;
        }

        if (event->state_05 == 5) {
            state->field_B8 -= lbl_8034A1B8;
            state->field_B8 += lbl_8034A1B4 * event->count_30;
        }
    }
}
