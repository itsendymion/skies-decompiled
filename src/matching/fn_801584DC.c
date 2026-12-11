typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipDisplaySlotFlashOrRemoveBitsState {
    u32 flags;
    char pad_04[0x38];
    u16 field_3c;
    u16 field_3e;
    u16 field_40;
    char pad_42[0x2a];
    u16 field_6c;
} ShipDisplaySlotFlashOrRemoveBitsState;

extern ShipDisplaySlotFlashOrRemoveBitsState *ship_display_slots[];

/*
 * Mode 1 marks the shown status bits in `mask` (+0x40, +0x6C, flag
 * 0x08000000); any other mode removes `mask` from the shown bits (+0x3C).
 */
void ship_display_slot_flash_or_remove_bits(int slot, u16 mask, int mode) {
    s16 index = slot;
    ShipDisplaySlotFlashOrRemoveBitsState *state = ship_display_slots[index];

    if (state == 0) {
        return;
    }

    if (mode == 1) {
        mask &= state->field_3c;
        if (mask == 0) {
            return;
        }

        state->field_40 |= mask;
        ship_display_slots[index]->field_6c = 0xff;
        ship_display_slots[index]->flags |= 0x08000000;
    } else {
        state->field_3c &= ~mask;
    }
}
