typedef signed int s32;

typedef struct ResourceSlots {
    void* slot0;
    void* slot1;
} ResourceSlots;

extern ResourceSlots card_work_areas;

extern void reset_button_track(void);
extern s32 fn_80249008(s32 index);
extern void arena_free_list0_clone(void* resource);

void memory_card_unmount_both(void) {
    if (card_work_areas.slot0 != 0) {
        s32 status;

        reset_button_track();
        status = fn_80249008(0);
        if (status == 0 || status == -3) {
            arena_free_list0_clone(card_work_areas.slot0);
            card_work_areas.slot0 = 0;
        }
    }

    if (card_work_areas.slot1 != 0) {
        s32 status;

        reset_button_track();
        status = fn_80249008(1);
        if (status == 0 || status == -3) {
            arena_free_list0_clone(card_work_areas.slot1);
            card_work_areas.slot1 = 0;
        }
    }
}
