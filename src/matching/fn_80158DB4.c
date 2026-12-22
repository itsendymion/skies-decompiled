typedef signed short s16;

typedef struct ShipGaugeSlotValueStepState {
    char pad_00[0x04];
    int field_04;
    char pad_08[0x0A];
    s16 field_12;
    int field_14;
    int field_18;
    char pad_1C[0x04];
    float field_20;
    float field_24;
    int field_28;
    int field_2C;
    char pad_30[0x04];
    int field_34;
    char pad_38[0x40];
    char field_78[0x16C];
    float field_1E4;
    char pad_1E8[0x06];
    s16 field_1EE;
} ShipGaugeSlotValueStepState;

typedef struct ShipGaugeSlotValueStepObject {
    char pad_00[0x24];
    ShipGaugeSlotValueStepState *state;
} ShipGaugeSlotValueStepObject;

extern double lbl_8034A938;
extern const float lbl_8034A950;
__declspec(section ".sdata2") extern const char ship_gauge_slot_value_step_format1[];
__declspec(section ".sdata2") extern const char ship_gauge_slot_value_step_format2[];
extern int fn_8025CB24(char *destination, const char *format, ...);

void ship_gauge_slot_value_step(ShipGaugeSlotValueStepObject *object)
{
    ShipGaugeSlotValueStepState *state = object->state;

    if (state->field_28 != state->field_34) {
        if (state->field_18 == 0) {
            if (state->field_28 > state->field_34) {
                state->field_18 = 1;
            } else if (state->field_28 < state->field_34) {
                state->field_18 = 2;
            }

            {
                int delta = state->field_28 - state->field_34;
                float abs_delta;

                state->field_28 = state->field_34;
                abs_delta = __fabs((float)delta);
                state->field_24 = (float)(int)abs_delta / lbl_8034A950;
            }
        }
    }

    switch (state->field_12) {
    case 3:
    case 4:
    case 6:
    case 8:
        if ((state->field_12 == 6 || state->field_12 == 8) && state->field_14 == 0) {
            fn_8025CB24(state->field_78, ship_gauge_slot_value_step_format1);
        } else {
            fn_8025CB24(state->field_78, ship_gauge_slot_value_step_format2, state->field_14);
        }
        goto update_value;
    case 10:
        goto mode_ten;
    case 5:
    case 7:
    case 9:
    default:
        goto default_mode;
    }

update_value:
    if (state->field_04 == 1) {
        if (state->field_18 == 1) {
            state->field_20 -= state->field_24;
            if (state->field_20 <= (float)state->field_34) {
                state->field_20 = (float)state->field_34;
                state->field_18 = 0;
            }
        } else if (state->field_18 == 2) {
            state->field_20 += state->field_24;
            if (state->field_20 >= (float)state->field_34) {
                state->field_20 = (float)state->field_34;
                state->field_18 = 0;
            }
        }
    }

    goto normalize;

mode_ten:
    fn_8025CB24(state->field_78, ship_gauge_slot_value_step_format2, state->field_14);
    state->field_1EE = 3;
    goto normalize;

default_mode:
    fn_8025CB24(state->field_78, ship_gauge_slot_value_step_format1);

normalize:
    state->field_1E4 = state->field_20 / (float)state->field_2C;
}
