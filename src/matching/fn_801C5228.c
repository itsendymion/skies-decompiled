typedef struct MenuResourceRootLoadChildData {
    char pad_00[0x20];
    void *field_20;
} MenuResourceRootLoadChildData;

typedef struct MenuResourceRootLoadChild {
    void *field_00;
    MenuResourceRootLoadChildData *data_04;
} MenuResourceRootLoadChild;

typedef struct MenuResourceRootLoadRoot {
    MenuResourceRootLoadChild *child_00;
    void *field_04;
    void *field_08;
    void *field_0C;
    void *field_10;
    void *slots_14[4];
    void *resource_24;
} MenuResourceRootLoadRoot;

extern MenuResourceRootLoadRoot menu_resource_root;
extern void *default_texture_list;

extern void *archive_load_whole(const char *path);
extern int archive_member_size(void *resource, int index);
extern int archive_total_size(void *resource);
extern void *arena_allocate_tracked(int size);
extern void *archive_member_data(void *resource, int index);
extern void words_copy_block(void *destination, void *source, int size);
extern void *arena_allocate_or_move_list0(void *resource, int size);
extern MenuResourceRootLoadChild *model_load_register_textures(void *resource);
extern void texture_cache_register_list(void *value);
extern void sprite_file_index(void *entry, void *descriptor);

void menu_resource_root_load(void *descriptor) {
    int index;
    void *entry;
    void *descriptor_entry;
    void *slot_descriptor;
    int size;
    int total;

    menu_resource_root.resource_24 = archive_load_whole(descriptor);
    size = archive_member_size(menu_resource_root.resource_24, 4);
    total = archive_total_size(menu_resource_root.resource_24);
    entry = arena_allocate_tracked(size);
    descriptor_entry = archive_member_data(menu_resource_root.resource_24, 4);
    words_copy_block(entry, descriptor_entry, size);
    menu_resource_root.resource_24 =
        arena_allocate_or_move_list0(menu_resource_root.resource_24, total - size);
    menu_resource_root.child_00 = model_load_register_textures(entry);
    texture_cache_register_list(menu_resource_root.child_00->data_04->field_20);
    menu_resource_root.field_08 = menu_resource_root.child_00->data_04->field_20;
    menu_resource_root.field_0C = &default_texture_list;

    for (index = 0; index < 4; index++) {
        menu_resource_root.slots_14[index] = arena_allocate_tracked(0x14);
        slot_descriptor =
            archive_member_data(menu_resource_root.resource_24, index);
        sprite_file_index(menu_resource_root.slots_14[index], slot_descriptor);
    }
}
