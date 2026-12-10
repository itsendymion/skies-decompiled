typedef signed int s32;
typedef signed char s8;

extern s8 ship_command_window[];

/*
 * Clears slot record -4..3 of the 5-byte table at ship_command_window + 0x14
 * to all -1. Also the slot-type callback in ship_command_type_callbacks (all but entry 4).
 */
void ship_command_slot_clear(s32 arg0) {
    s32 offset;
    s32 value;

    if (arg0 < -4) {
        return;
    }

    if (arg0 >= 4) {
        return;
    }

    offset = arg0 * 5;
    value = -1;
    ship_command_window[offset + 0x14] = value;
    ship_command_window[offset + 0x15] = value;
    ship_command_window[offset + 0x16] = value;
    ship_command_window[offset + 0x17] = value;
    ship_command_window[offset + 0x18] = value;
}
