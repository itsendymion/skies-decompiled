/*
 * Map effect header flags to a render mode for battle_effect_draw_quad:
 * 0x80 -> 1, 0x40 -> 2, 0x10 -> 3, else 0 (first match wins).
 */
int battle_effect_flags_to_render_mode(unsigned int flags) {
    if ((flags & 0x80) != 0) {
        return 1;
    }
    if ((flags & 0x40) != 0) {
        return 2;
    }
    if ((flags & 0x10) != 0) {
        return 3;
    }
    return 0;
}
