typedef signed short s16;
typedef unsigned int u32;

typedef struct ShipDisplaySlotSetModeState {
    u32 flags;
    char pad_04[0x0e];
    s16 field_12;
} ShipDisplaySlotSetModeState;

extern ShipDisplaySlotSetModeState* ship_display_slots[];

/*
 * Sets a display slot's mode (+0x12); mode 9 also sets flag 0x02000000.
 */
void ship_display_slot_set_mode(int slot, int value) {
    ShipDisplaySlotSetModeState* state = ship_display_slots[(s16)slot];

    if (state == 0) {
        return;
    }

    state->field_12 = value;

    if ((s16)value == 9) {
        ship_display_slots[(s16)slot]->flags |= 0x02000000;
    }
}
