extern char menu_screen_table[];
extern void ship_stats_active_selectors(void *arg0, void *arg1);
extern void ship_stats_maximum_hp(void *arg0, void *arg1);

/*
 * Computes the ship's maximum HP: builds the active crew selector list
 * and evaluates ship_stats_maximum_hp on the ship record (menu_screen_table + 4).
 * Retail leaves ship_stats_maximum_hp's result in r3; both callers use it as the
 * return value even though this definition is void.
 */
void field_menu_ship_max_hp(void) {
    char local[0x14];
    void *ptr = *(void **)(menu_screen_table + 4);

    /* ship_stats_active_selectors always writes 0x16 bytes; the extra two land in frame padding. */
    ship_stats_active_selectors(local, menu_screen_table);
    ship_stats_maximum_hp(ptr, local);
}
