typedef signed int s32;

typedef struct {
    void* slot0;
    void* slot1;
} ResourceSlots;

typedef struct {
    s32 slot0;
    s32 slot1;
} FlagSlots;

extern ResourceSlots card_work_areas;
extern FlagSlots card_mounted;

extern void reset_button_track(void);
extern s32 fn_80249008(s32 index);
extern void arena_free_list0_clone(void* resource);

/* Memory-card slot 1 detach callback: unmounts and frees the channel's
 * work area when unmount reports 0 or -3, then clears the channel word.
 */
void memory_card_slot1_detached(void) {
    if (card_work_areas.slot1 != 0) {
        s32 status;

        reset_button_track();
        status = fn_80249008(1);
        /* ready / no card */
        if (status == 0 || status == -3) {
            arena_free_list0_clone(card_work_areas.slot1);
            card_work_areas.slot1 = 0;
        }
    }

    card_mounted.slot1 = 0;
}
