typedef struct ShipGaugeGroupLoadResourcesInner {
    unsigned char pad00[0x20];
    void *field20;
} ShipGaugeGroupLoadResourcesInner;

typedef struct ShipGaugeGroupLoadResourcesOwner {
    unsigned char pad00[4];
    ShipGaugeGroupLoadResourcesInner *field04;
} ShipGaugeGroupLoadResourcesOwner;

extern unsigned char ship_hud_archive_name[];
extern void *ship_hud_archive;
extern ShipGaugeGroupLoadResourcesOwner *ship_hud_model4;
extern ShipGaugeGroupLoadResourcesOwner *ship_hud_model5;
extern ShipGaugeGroupLoadResourcesOwner *ship_hud_model6;
extern void *ship_hud_sprites0;
extern void *ship_hud_sprites1;
extern void *ship_hud_sprites2;
extern void *ship_hud_sprites3;

extern void *archive_load_whole(void *);
extern int archive_member_size(void *, int);
extern int archive_total_size(void *);
extern int arena_allocate_tracked(int);
extern void *archive_member_data(void *, int);
extern void words_copy_block(void *, void *, int);
extern void *arena_allocate_or_move_list0(void *, int);
extern ShipGaugeGroupLoadResourcesOwner *model_load_register_textures(void *);
extern void texture_cache_register_list(void *);
extern void sprite_file_index(void *, int);

void ship_gauge_group_load_resources(void) {
    int size;
    int end;
    int consumed;
    void *data;
    void *source;
    int source0;

    ship_hud_archive = archive_load_whole(ship_hud_archive_name);

    size = archive_member_size(ship_hud_archive, 6);
    end = archive_total_size(ship_hud_archive);
    data = (void *)arena_allocate_tracked(size);
    source = archive_member_data(ship_hud_archive, 6);
    words_copy_block(data, source, size);
    ship_hud_archive = arena_allocate_or_move_list0(ship_hud_archive, end - size);
    ship_hud_model6 = model_load_register_textures(data);
    texture_cache_register_list(ship_hud_model6->field04->field20);

    consumed = size;
    size = archive_member_size(ship_hud_archive, 5);
    end = archive_total_size(ship_hud_archive) - consumed;
    data = (void *)arena_allocate_tracked(size);
    words_copy_block(data, archive_member_data(ship_hud_archive, 5), size);
    ship_hud_archive = arena_allocate_or_move_list0(ship_hud_archive, end - size);
    consumed += size;
    ship_hud_model5 = model_load_register_textures(data);
    texture_cache_register_list(ship_hud_model5->field04->field20);

    size = archive_member_size(ship_hud_archive, 4);
    end = archive_total_size(ship_hud_archive) - consumed;
    data = (void *)arena_allocate_tracked(size);
    words_copy_block(data, archive_member_data(ship_hud_archive, 4), size);
    ship_hud_archive = arena_allocate_or_move_list0(ship_hud_archive, end - size);
    ship_hud_model4 = model_load_register_textures(data);
    texture_cache_register_list(ship_hud_model4->field04->field20);

    ship_hud_sprites0 = (void *)arena_allocate_tracked(0x14);
    source0 = (int)archive_member_data(ship_hud_archive, 0);
    sprite_file_index(ship_hud_sprites0, source0);
    ship_hud_sprites1 = (void *)arena_allocate_tracked(0x14);
    sprite_file_index(ship_hud_sprites1, (int)archive_member_data(ship_hud_archive, 1));
    ship_hud_sprites2 = (void *)arena_allocate_tracked(0x14);
    sprite_file_index(ship_hud_sprites2, (int)archive_member_data(ship_hud_archive, 2));
    ship_hud_sprites3 = (void *)arena_allocate_tracked(0x14);
    sprite_file_index(ship_hud_sprites3, (int)archive_member_data(ship_hud_archive, 3));
}
