typedef signed short s16;
typedef unsigned int u32;

typedef struct ShipDisplaySlotSetTargetState {
    u32 flags;
    char pad_04[0xe];
    s16 field_12;
    int field_14;
    char pad_18[0x10];
    int field_28;
    int field_2c;
    char pad_30[0x4];
    int field_34;
    char pad_38[0x1b6];
    s16 field_1ee;
} ShipDisplaySlotSetTargetState;

extern ShipDisplaySlotSetTargetState *ship_display_slots[];

/*
 * Sets a display slot's target value from a signed delta: direction,
 * clamped target (+0x34), step size, and a redraw flag for modes 3/4/6/8/10.
 */
void ship_display_slot_set_target(int slot, int value) {
    s16 index = slot;
    float abs_value;

    if (ship_display_slots[index] == 0) {
        return;
    }

    if (value == 0) {
        ship_display_slots[index]->field_1ee = 0;
    } else if (value < 0) {
        /* +0x1EE direction: 0 none, 1 decreasing, 2 increasing. */
        ship_display_slots[index]->field_1ee = 1;
    } else if (value > 0) {
        ship_display_slots[index]->field_1ee = 2;
    }

    /* Target = current (+0x28) + delta, clamped to [0, max +0x2C]. */
    ship_display_slots[index]->field_34 = value + ship_display_slots[index]->field_28;

    if (ship_display_slots[index]->field_34 >= ship_display_slots[index]->field_2c) {
        ship_display_slots[index]->field_34 = ship_display_slots[index]->field_2c;
    } else if (ship_display_slots[index]->field_34 <= 0) {
        ship_display_slots[index]->field_34 = 0;
    }

    abs_value = __fabs((float)value);
    ship_display_slots[index]->field_14 = (int)abs_value;

    switch (ship_display_slots[index]->field_12) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 10:
        ship_display_slots[index]->flags |= 0x00800000;
        break;
    }
}
