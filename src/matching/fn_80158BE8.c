typedef signed short s16;
typedef unsigned char u8;

typedef struct ShipGaugeSlotFadeStepState {
    char pad_00[0x04];
    int field_04;
    char pad_08[0x3C];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    char pad_4A[0x24];
    s16 field_6E;
    char pad_70[0x4E];
    u8 field_BE;
    char pad_BF[0x23];
    u8 field_E2;
    char pad_E3[0x23];
    u8 field_106;
    char pad_107[0x23];
    u8 field_12A;
    char pad_12B[0x23];
    u8 field_14E;
    char pad_14F[0x23];
    u8 field_172;
    char pad_173[0x23];
    u8 field_196;
    char pad_197[0x23];
    u8 field_1BA;
    char pad_1BB[0x35];
    u8 field_1F0;
} ShipGaugeSlotFadeStepState;

typedef struct ShipGaugeSlotFadeStepObject {
    char pad_00[0x24];
    ShipGaugeSlotFadeStepState *state;
} ShipGaugeSlotFadeStepObject;

extern double lbl_8034A938;
extern double fn_802623AC(float value);

void ship_gauge_slot_fade_step(ShipGaugeSlotFadeStepObject *object)
{
    ShipGaugeSlotFadeStepState *state = object->state;

    if (state->field_44 == 0) {
        state->field_1F0 = 0xFF;
        return;
    } else if (state->field_48 > 0) {
        state->field_48--;
        if (state->field_44 == 1) {
            state->field_1F0 = 0;
        } else {
            state->field_1F0 = 0xFF;
        }
    } else if (state->field_44 == 1) {
        float amount = (float)fn_802623AC((float)(0x100 / state->field_46));
        state->field_6E = (s16)((float)state->field_6E + amount);
        if (state->field_6E >= 0xFF) {
            state->field_6E = 0xFF;
            state->field_44 = 0;
        }
    } else {
        float amount = (float)fn_802623AC((float)(0x100 / state->field_46));
        state->field_6E = (s16)((float)state->field_6E - amount);
        if (state->field_6E <= 0) {
            state->field_6E = 0;
            state->field_44 = 0;
            state->field_04 = 0;
        }
    }

    state->field_1F0 = (u8)state->field_6E;
    state->field_BE = (u8)state->field_6E;
    state->field_E2 = (u8)state->field_6E;
    state->field_106 = (u8)state->field_6E;
    state->field_12A = (u8)state->field_6E;
    state->field_14E = (u8)state->field_6E;
    state->field_172 = (u8)state->field_6E;
    state->field_196 = (u8)state->field_6E;
    state->field_1BA = (u8)state->field_6E;

    return;
}
