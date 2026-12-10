typedef unsigned int u32;

typedef struct Inner8022A2E4 {
    char pad_00[0x20];
    void *value_20;
} Inner8022A2E4;

typedef struct Object8022A2E4 {
    char pad_00[4];
    Inner8022A2E4 *inner_04;
} Object8022A2E4;

extern Object8022A2E4 *lbl_80347854;
extern Object8022A2E4 *lbl_80347850;
extern u32 lbl_8034781C;
extern u32 main_mode_states[];

extern void texture_cache_release_list(void *value, int mode);
extern void arena_free_list0_clone(Object8022A2E4 *object);
extern void memory_card_unmount_both(void);

void title_release_boot_models(void) {
    u32 count;
    u32 next;
    u32 state;

    texture_cache_release_list(lbl_80347854->inner_04->value_20, 1);
    arena_free_list0_clone(lbl_80347854);
    lbl_80347854 = 0;

    texture_cache_release_list(lbl_80347850->inner_04->value_20, 1);
    arena_free_list0_clone(lbl_80347850);
    lbl_80347850 = 0;

    memory_card_unmount_both();
    count = lbl_8034781C;
    next = count + 1;
    state = (count & 1) + 7;
    lbl_8034781C = next;
    main_mode_states[3] = state;
}
