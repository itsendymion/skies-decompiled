typedef signed short s16;
typedef unsigned int u32;

typedef struct ShipDisplaySlotHideState {
    u32 flags;
    int field_04;
    char pad_08[0x34];
    s16 field_3c;
    s16 field_3e;
} ShipDisplaySlotHideState;

extern ShipDisplaySlotHideState *ship_display_slots[];

/*
 * Hides an unlocked display slot and clears its status masks.
 */
void ship_display_slot_hide(int slot) {
    ShipDisplaySlotHideState *state = ship_display_slots[(s16)slot];

    if (state == 0) {
        return;
    }

    if (state->flags & 0x40000000) {
        return;
    }

    state->field_04 = 0;
    ship_display_slots[(s16)slot]->field_3e = 0;
    ship_display_slots[(s16)slot]->field_3c = 0;
}
