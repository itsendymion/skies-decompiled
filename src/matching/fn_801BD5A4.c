typedef int s32;

typedef struct WantedListReleaseResourcesInner {
    char pad_0[0x20];
    void *field_20;
} WantedListReleaseResourcesInner;

typedef struct WantedListReleaseResourcesOuter {
    char pad_0[4];
    WantedListReleaseResourcesInner *field_4;
} WantedListReleaseResourcesOuter;

extern void *lbl_803471A8;
extern void *lbl_803471AC;
extern void *lbl_803471B0;
extern WantedListReleaseResourcesOuter *lbl_803471B4;

void sprite_file_release_table(void *arg0);
void arena_free_list0_clone(void *arg0);
void texture_cache_release_list(void *arg0, s32 arg1);

/* Wanted-list teardown: releases the two entry wrappers, the loaded model
 * resource and the trimmed archive loaded by wanted_list_load_archive.
 */
void wanted_list_release_resources(void) {
    if (lbl_803471A8 != 0) {
        sprite_file_release_table(lbl_803471A8);
        arena_free_list0_clone(lbl_803471A8);
        lbl_803471A8 = 0;
    }

    if (lbl_803471AC != 0) {
        sprite_file_release_table(lbl_803471AC);
        arena_free_list0_clone(lbl_803471AC);
        lbl_803471AC = 0;
    }

    if (lbl_803471B4 != 0) {
        texture_cache_release_list(lbl_803471B4->field_4->field_20, 0);
        arena_free_list0_clone(lbl_803471B4);
        lbl_803471B4 = 0;
    }

    if (lbl_803471B0 != 0) {
        arena_free_list0_clone(lbl_803471B0);
        lbl_803471B0 = 0;
    }
}
