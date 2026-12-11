typedef struct LoaderReleaseOwner {
    char pad_00[0x4];
    char subobject_04[0x6C];
    void *field_70;
    char pad_74[0x4];
    void *field_78;
} LoaderReleaseOwner;

extern int fn_8023A8E0(void *arg0);
extern void arena_free_list0_clone(void *arg0);

#pragma optimize_for_size on
/*
 * Closes a loader's DVD file, frees its chunk (+0x70) and header/window
 * (+0x78) buffers and then the loader itself.
 */
void loader_release(LoaderReleaseOwner *arg0) {
    fn_8023A8E0(arg0->subobject_04);

    if (arg0->field_70 != 0) {
        arena_free_list0_clone(arg0->field_70);
        arg0->field_70 = 0;
    }

    if (arg0->field_78 != 0) {
        arena_free_list0_clone(arg0->field_78);
        arg0->field_78 = 0;
    }

    arena_free_list0_clone(arg0);
}
#pragma optimize_for_size reset
