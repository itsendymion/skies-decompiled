typedef signed int s32;
typedef signed char s8;

extern s8 ship_command_window[];

/* Type-4 entry of the clear table ship_command_type_callbacks: set command entry arg0 (five
   bytes at ship_command_window + 0x14 + arg0 * 5) to -1. */
void ship_command_entry_clear(s32 arg0) {
    s32 offset;
    s32 value;

    /* retail also accepts -4..-1; the dispatcher only passes 0..3 */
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
