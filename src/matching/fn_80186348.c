typedef int s32;

typedef struct Fn80186348Inner {
    char pad_0[0x20];
    void *field_20;
} Fn80186348Inner;

typedef struct Fn80186348Outer {
    char pad_0[4];
    Fn80186348Inner *field_4;
} Fn80186348Outer;

extern void *lbl_803470D8;
extern void *lbl_803470DC;
extern void *lbl_803470E0;
extern Fn80186348Outer *lbl_803470E4;

void sprite_file_release_table(void *arg0);
void arena_free_list0_clone(void *arg0);
void texture_cache_release_list(void *arg0, s32 arg1);

void mural_screen_release_resources(void) {
    if (lbl_803470DC != 0) {
        sprite_file_release_table(lbl_803470DC);
        arena_free_list0_clone(lbl_803470DC);
        lbl_803470DC = 0;
    }

    if (lbl_803470D8 != 0) {
        sprite_file_release_table(lbl_803470D8);
        arena_free_list0_clone(lbl_803470D8);
        lbl_803470D8 = 0;
    }

    if (lbl_803470E4 != 0) {
        texture_cache_release_list(lbl_803470E4->field_4->field_20, 0);
        arena_free_list0_clone(lbl_803470E4);
        lbl_803470E4 = 0;
    }

    if (lbl_803470E0 != 0) {
        arena_free_list0_clone(lbl_803470E0);
        lbl_803470E0 = 0;
    }
}
