/*
 * Colour for a stat comparison (0xAARRGGBB): dark green when the new value
 * rose, dark red when it fell, default text colour when unchanged.
 */
int field_menu_stat_comparison_colour(int left, int right) {
    if (left > right) {
        return 0xFF2B5000;
    }
    if (left < right) {
        return 0xFF800000;
    }
    return 0xFF201008;
}
