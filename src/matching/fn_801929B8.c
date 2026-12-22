typedef signed short s16;

extern void *menu_sound_handles[];

extern void *menu_sound_play(int slot);

/*
 * Resolves a menu resource slot (menu_sound_play), caches the handle in
 * menu_sound_handles[slot] and returns it. The slot is not range-checked.
 */
void *field_menu_resolve_resource_slot(int slot) {
    menu_sound_handles[slot] = menu_sound_play((s16)slot);
    return menu_sound_handles[slot];
}
