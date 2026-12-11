typedef signed short s16;

typedef struct ShipDisplaySlotShowState {
    char pad_00[0x4];
    int field_04;
    char pad_08[0x66];
    s16 field_6e;
} ShipDisplaySlotShowState;

extern ShipDisplaySlotShowState* ship_display_slots[];

/*
 * Shows a display slot at full opacity (visible +0x04, alpha +0x6E).
 */
void ship_display_slot_show(int slot) {
    ShipDisplaySlotShowState* state = ship_display_slots[(s16)slot];

    if (state != 0) {
        state->field_04 = 1;
        ship_display_slots[(s16)slot]->field_6e = 0xff;
    }
}
