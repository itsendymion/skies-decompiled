typedef struct MenuResourceRootReleaseLeaf {
    void *field_00;
    void *field_04;
    void *field_08;
    void *field_0C;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1C;
    void *field_20;
} MenuResourceRootReleaseLeaf;

typedef struct MenuResourceRootReleaseRootChild {
    void *field_00;
    MenuResourceRootReleaseLeaf *leaf_04;
} MenuResourceRootReleaseRootChild;

typedef struct MenuResourceRootReleaseRoot {
    MenuResourceRootReleaseRootChild *child_00;
    void *field_04;
    void *field_08;
    void *field_0C;
    void *field_10;
    void *slots_14[4];
    void *resource_24;
} MenuResourceRootReleaseRoot;

extern MenuResourceRootReleaseRoot lbl_803082D0;

extern void sprite_file_release_table(void *resource);
extern void texture_cache_release_list(void *resource, int mode);
extern void arena_free_list0_clone(void *resource);

void menu_resource_root_release(void *object) {
    int index;

    for (index = 0; index < 4; index++) {
        if (lbl_803082D0.slots_14[index] != 0) {
            sprite_file_release_table(lbl_803082D0.slots_14[index]);
            arena_free_list0_clone(lbl_803082D0.slots_14[index]);
            lbl_803082D0.slots_14[index] = 0;
        }
    }

    texture_cache_release_list(lbl_803082D0.child_00->leaf_04->field_20, 1);
    arena_free_list0_clone(lbl_803082D0.child_00);
    lbl_803082D0.child_00 = 0;
    arena_free_list0_clone(lbl_803082D0.resource_24);
    lbl_803082D0.resource_24 = 0;
}
