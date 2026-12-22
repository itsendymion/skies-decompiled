typedef unsigned int u32;

typedef struct TitleReleaseBootModelsInner {
    char pad_00[0x20];
    void *value_20;
} TitleReleaseBootModelsInner;

typedef struct TitleReleaseBootModelsObject {
    char pad_00[4];
    TitleReleaseBootModelsInner *inner_04;
} TitleReleaseBootModelsObject;

extern TitleReleaseBootModelsObject *boot_screen_model;
extern TitleReleaseBootModelsObject *warning_screen_model;
extern u32 title_boot_screen_count;
extern u32 main_mode_states[];

extern void texture_cache_release_list(void *value, int mode);
extern void arena_free_list0_clone(TitleReleaseBootModelsObject *object);
extern void memory_card_unmount_both(void);

void title_release_boot_models(void) {
    u32 count;
    u32 next;
    u32 state;

    texture_cache_release_list(boot_screen_model->inner_04->value_20, 1);
    arena_free_list0_clone(boot_screen_model);
    boot_screen_model = 0;

    texture_cache_release_list(warning_screen_model->inner_04->value_20, 1);
    arena_free_list0_clone(warning_screen_model);
    warning_screen_model = 0;

    memory_card_unmount_both();
    count = title_boot_screen_count;
    next = count + 1;
    state = (count & 1) + 7;
    title_boot_screen_count = next;
    main_mode_states[3] = state;
}
