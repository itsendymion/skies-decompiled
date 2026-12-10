typedef unsigned long size_t;

extern unsigned char ship_effect_flags_previous[];
extern unsigned char ship_effect_flags_current[];
extern void *memcpy(void *dest, const void *src, size_t count);
extern void *memset(void *dest, int value, size_t count);

/* Rolls the once-per-frame effect flags: current (ship_effect_flags_current) becomes
 * previous (ship_effect_flags_previous), then current is cleared (100 words each). */
void ship_roll_frame_effect_flags(void) {
    memcpy(ship_effect_flags_previous, ship_effect_flags_current, 0x190);
    memset(ship_effect_flags_current, 0, 0x190);
}
