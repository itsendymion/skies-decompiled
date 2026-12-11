typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct ShipDisplaySlotStartFadeState {
    u32 flags;
    int field_04;
    char pad_08[0x3c];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    char pad_4a[0x24];
    s16 field_6e;
} ShipDisplaySlotStartFadeState;

extern ShipDisplaySlotStartFadeState *ship_display_slots[];

/*
 * Starts a display slot fade: mode 1 fades in, mode 2 fades out, mode 3
 * also locks slots 4..7 (flag 0x40000000) before fading out.
 * value_a is the fade duration (+0x46), value_b the delay (+0x48).
 */
void ship_display_slot_start_fade(int slot, s8 mode, s16 value_a, s16 value_b) {
    s16 index = slot;
    ShipDisplaySlotStartFadeState *state = ship_display_slots[index];
    u32 flags;

    if (state == 0) {
        return;
    }

    flags = state->flags;
    if (flags & 0x40000000) {
        return;
    }

    switch (mode) {
    case 1:
        if (state->field_04 != 0) {
            return;
        }
        state->field_04 = 1;
        state->field_44 = 1;
        state->field_6e = 0;
        state->field_46 = value_a;
        state->field_48 = value_b;
        return;
    /* Case 3 locks, then falls through into the fade-out of case 2. */
    case 3:
        if (state->field_04 == 1 && index >= 4) {
            state->flags = flags | 0x40000000;
        }
    case 2:
        if (state->field_04 != 1) {
            return;
        }

        state->field_44 = 2;
        state->field_6e = 0xff;
        state->field_46 = value_a;
        state->field_48 = value_b;
        return;
    }
}
