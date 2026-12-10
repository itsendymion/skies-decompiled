typedef signed int s32;

extern void* lbl_8034718C;
extern s32 lbl_80347184;

extern void reset_button_track(void);
extern s32 fn_80249008(s32 index);
extern void arena_free_list0_clone(void* resource);

/* Memory-card slot 0 detach callback: unmounts and frees the channel's
 * work area when unmount reports 0 or -3, then clears the channel word.
 */
void memory_card_slot0_detached(void) {
    if (lbl_8034718C != 0) {
        s32 status;

        reset_button_track();
        status = fn_80249008(0);
        /* ready / no card */
        if (status == 0 || status == -3) {
            arena_free_list0_clone(lbl_8034718C);
            lbl_8034718C = 0;
        }
    }

    lbl_80347184 = 0;
}
