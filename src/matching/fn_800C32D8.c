typedef struct ResourceModel {
    unsigned char pad_00[0x20];
    void *model_20;
} ResourceModel;

typedef struct Resource {
    unsigned char pad_00[4];
    ResourceModel *owner_04;
} Resource;

extern void *route_archive_sprites;
extern void *route_archive;
extern Resource *route_archive_model;

extern void sprite_file_release_table(void *object);
extern void arena_free_list0_clone(void *object);
extern void texture_cache_release_list(void *model, int mode);

void route_archive_release(void) {
    if (route_archive_sprites != 0) {
        sprite_file_release_table(route_archive_sprites);
        arena_free_list0_clone(route_archive_sprites);
        route_archive_sprites = 0;
    }

    texture_cache_release_list(route_archive_model->owner_04->model_20, 0);
    arena_free_list0_clone(route_archive_model);
    route_archive_model = 0;

    arena_free_list0_clone(route_archive);
    route_archive = 0;
}
