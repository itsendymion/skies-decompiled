typedef signed int s32;

extern void* card_work_areas;
extern s32 card_mounted;

extern void reset_button_track(void);
extern s32 fn_80249008(s32 index);
extern void arena_free_list0_clone(void* resource);

/* Memory-card slot 0 detach callback: unmounts and frees the channel's
 * work area when unmount reports 0 or -3, then clears the channel word.
 */
void memory_card_slot0_detached(void) {
    if (card_work_areas != 0) {
        s32 status;

        reset_button_track();
        status = fn_80249008(0);
        /* ready / no card */
        if (status == 0 || status == -3) {
            arena_free_list0_clone(card_work_areas);
            card_work_areas = 0;
        }
    }

    card_mounted = 0;
}
