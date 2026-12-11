typedef signed short s16;

typedef struct ShipTimedEffectsStepState {
    unsigned char pad_00[0x1C];
    s16 value_1C;
    s16 delta_1E;
    s16 value_20;
    s16 delta_22;
    s16 value_24;
    s16 delta_26;
    unsigned char pad_28[0x18];
    s16 value_40;
    s16 delta_42;
    unsigned char pad_44[0x0C];
    s16 timer_50;
    s16 timer_52;
    s16 timer_54;
    s16 timer_56;
    unsigned char pad_58[0x1E];
    s16 value_76;
    s16 delta_78;
    s16 value_7A;
    s16 delta_7C;
    unsigned char pad_7E[0x1A];
    s16 value_98;
    s16 delta_9A;
    s16 value_9C;
    s16 delta_9E;
    unsigned char pad_A0[0x1A];
    s16 value_BA;
    s16 delta_BC;
    s16 value_BE;
    s16 delta_C0;
    unsigned char pad_C2[0x1A];
    s16 value_DC;
    s16 delta_DE;
    s16 value_E0;
    s16 delta_E2;
    unsigned char pad_E4[0x1A];
    s16 value_FE;
    s16 delta_100;
    s16 value_102;
    s16 delta_104;
} ShipTimedEffectsStepState;

extern s16 *ship_battle_table;

void ship_timed_effects_step(ShipTimedEffectsStepState *state, int mode)
{
    s16 *flags;

    if (mode == 0) {
        flags = ship_battle_table;
    } else {
        flags = ship_battle_table + 1;
    }

    if (state->timer_50 > 0) {
        state->timer_50 -= 1;
        if (state->timer_50 == 0) {
            *flags &= ~0x1;
            state->value_1C -= state->delta_1E;
            state->delta_1E = 0;
            state->value_76 -= state->delta_78;
            state->delta_78 = 0;
            state->value_98 -= state->delta_9A;
            state->delta_9A = 0;
            state->value_BA -= state->delta_BC;
            state->delta_BC = 0;
            state->value_DC -= state->delta_DE;
            state->delta_DE = 0;
            state->value_FE -= state->delta_100;
            state->delta_100 = 0;
        }
    }

    if (state->timer_52 > 0) {
        state->timer_52 -= 1;
        if (state->timer_52 == 0) {
            *flags &= ~0x2;
            state->value_24 -= state->delta_26;
            state->delta_26 = 0;
        }
    }

    if (state->timer_54 > 0) {
        state->timer_54 -= 1;
        if (state->timer_54 == 0) {
            *flags &= ~0x4;
            state->value_1C -= state->delta_1E;
            state->delta_1E = 0;
            state->value_20 -= state->delta_22;
            state->delta_22 = 0;
            state->value_40 -= state->delta_42;
            state->delta_42 = 0;
            state->value_76 -= state->delta_78;
            state->delta_78 = 0;
            state->value_7A -= state->delta_7C;
            state->delta_7C = 0;
            state->value_98 -= state->delta_9A;
            state->delta_9A = 0;
            state->value_9C -= state->delta_9E;
            state->delta_9E = 0;
            state->value_BA -= state->delta_BC;
            state->delta_BC = 0;
            state->value_BE -= state->delta_C0;
            state->delta_C0 = 0;
            state->value_DC -= state->delta_DE;
            state->delta_DE = 0;
            state->value_E0 -= state->delta_E2;
            state->delta_E2 = 0;
            state->value_FE -= state->delta_100;
            state->delta_100 = 0;
            state->value_102 -= state->delta_104;
            state->delta_104 = 0;
        }
    }

    if (state->timer_56 > 0) {
        state->timer_56 -= 1;
        if (state->timer_56 == 0) {
            *flags &= ~0x8;
        }
    }
}
