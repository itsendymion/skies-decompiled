typedef signed char s8;

extern s8 settings_option_values;

/*
 * Returns option display byte [index] (0..3, unchecked), filled by settings_refresh_option_bytes:
 * [0] mono, [1] flag 0x443, [2] !flag 0x444, [3] flag 0x445.
 */
int field_menu_option_display_byte(s8 index) {
    return (&settings_option_values)[index];
}
