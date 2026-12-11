typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipDisplaySlotAddStatusState {
    u32 flags;
    char pad_04[0x38];
    u16 field_3c;
    u16 field_3e;
} ShipDisplaySlotAddStatusState;

extern ShipDisplaySlotAddStatusState *ship_display_slots[];

/*
 * Adds status bits to a display slot: +0x3E = latest bits, +0x3C |= bits.
 */
void ship_display_slot_add_status(int slot, u16 value) {
    ShipDisplaySlotAddStatusState *state = ship_display_slots[(s16)slot];

    if (state == 0) {
        return;
    }

    state->flags |= 0x20000000;
    ship_display_slots[(s16)slot]->field_3e = value;
    ship_display_slots[(s16)slot]->field_3c |= value;
}
