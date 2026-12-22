typedef signed int s32;

typedef struct {
    void *slot0;
    void *slot1;
} ResourceSlots;

extern ResourceSlots card_work_areas;
extern void *memory_card_banner_tpl;
extern void *memory_card_icon_tpl;

extern void arena_free_list0_clone(void *resource);
extern void tpl_release_palette(void *record);

/* Save-menu teardown: frees both memory-card work areas (without
 * unmounting) and releases the two resident files loaded by save_menu_load_resident_files.
 */
void save_menu_teardown(void) {
    void **slot = &card_work_areas.slot0;
    s32 i;

    for (i = 0; i < 2; i++, slot++) {
        if (*slot != 0) {
            arena_free_list0_clone(*slot);
            *slot = 0;
        }
    }

    if (memory_card_banner_tpl != 0) {
        tpl_release_palette(&memory_card_banner_tpl);
        memory_card_banner_tpl = 0;
    }

    if (memory_card_icon_tpl != 0) {
        tpl_release_palette(&memory_card_icon_tpl);
        memory_card_icon_tpl = 0;
    }
}
