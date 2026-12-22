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

extern MenuResourceRootReleaseRoot menu_resource_root;

extern void sprite_file_release_table(void *resource);
extern void texture_cache_release_list(void *resource, int mode);
extern void arena_free_list0_clone(void *resource);

void menu_resource_root_release(void *object) {
    int index;

    for (index = 0; index < 4; index++) {
        if (menu_resource_root.slots_14[index] != 0) {
            sprite_file_release_table(menu_resource_root.slots_14[index]);
            arena_free_list0_clone(menu_resource_root.slots_14[index]);
            menu_resource_root.slots_14[index] = 0;
        }
    }

    texture_cache_release_list(menu_resource_root.child_00->leaf_04->field_20, 1);
    arena_free_list0_clone(menu_resource_root.child_00);
    menu_resource_root.child_00 = 0;
    arena_free_list0_clone(menu_resource_root.resource_24);
    menu_resource_root.resource_24 = 0;
}
