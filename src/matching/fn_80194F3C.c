/* Conflicts with the definition `void ship_stats_selectors_apply_shared(void)` (fn_8021B2B4.c);
   the argument is only forwarded in r3 and never read. */
extern void ship_stats_selectors_apply_shared(void* object);

/*
 * Rebuilds the crew selector list and reapplies the ship configuration
 * (ship_stats_selectors_apply_shared). Callers use void(void); the object argument is not real,
 * since ship_stats_selectors_apply_shared takes none.
 */
void field_menu_recompute_ship_stats(void* object) {
    ship_stats_selectors_apply_shared(object);
}
