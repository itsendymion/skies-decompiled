typedef signed short s16;

extern void *lbl_80308088[];

extern void *menu_sound_play(int slot);

/*
 * Resolves a menu resource slot (menu_sound_play), caches the handle in
 * lbl_80308088[slot] and returns it. The slot is not range-checked.
 */
void *field_menu_resolve_resource_slot(int slot) {
    lbl_80308088[slot] = menu_sound_play((s16)slot);
    return lbl_80308088[slot];
}
