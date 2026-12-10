typedef signed short s16;

extern int ship_crew_entry_count;

extern void ship_display_slot_hide(int slot);

/*
 * Hides every display slot (count ship_crew_entry_count).
 */
void ship_display_slots_hide_all(void) {
    int slot = 0;

    while (slot < ship_crew_entry_count) {
        ship_display_slot_hide((s16)slot);
        slot++;
    }
}
