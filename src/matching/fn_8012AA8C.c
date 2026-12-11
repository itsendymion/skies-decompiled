typedef struct ShipGaugeGroupReleaseResourcesInner {
    unsigned char pad00[0x20];
    void *field20;
} ShipGaugeGroupReleaseResourcesInner;

typedef struct ShipGaugeGroupReleaseResourcesOwner {
    unsigned char pad00[4];
    ShipGaugeGroupReleaseResourcesInner *field04;
} ShipGaugeGroupReleaseResourcesOwner;

extern void *ship_hud_sprites0;
extern void *ship_hud_sprites1;
extern void *ship_hud_sprites2;
extern void *ship_hud_sprites3;
extern ShipGaugeGroupReleaseResourcesOwner *ship_hud_model4;
extern ShipGaugeGroupReleaseResourcesOwner *ship_hud_model5;
extern ShipGaugeGroupReleaseResourcesOwner *ship_hud_model6;
extern void *ship_hud_archive;

extern void sprite_file_release_table(void *);
extern void texture_cache_release_list(void *, int);
extern void arena_free_list0_clone(void *);

void ship_gauge_group_release_resources(void) {
    if (ship_hud_sprites0 != 0) {
        sprite_file_release_table(ship_hud_sprites0);
    }
    if (ship_hud_sprites1 != 0) {
        sprite_file_release_table(ship_hud_sprites1);
    }
    if (ship_hud_sprites2 != 0) {
        sprite_file_release_table(ship_hud_sprites2);
    }
    if (ship_hud_sprites3 != 0) {
        sprite_file_release_table(ship_hud_sprites3);
    }
    if (ship_hud_model4 != 0) {
        texture_cache_release_list(ship_hud_model4->field04->field20, 1);
        arena_free_list0_clone(ship_hud_model4);
        ship_hud_model4 = 0;
    }
    if (ship_hud_model5 != 0) {
        texture_cache_release_list(ship_hud_model5->field04->field20, 1);
        arena_free_list0_clone(ship_hud_model5);
        ship_hud_model5 = 0;
    }
    if (ship_hud_model6 != 0) {
        texture_cache_release_list(ship_hud_model6->field04->field20, 1);
        arena_free_list0_clone(ship_hud_model6);
        ship_hud_model6 = 0;
    }
    if (ship_hud_archive != 0) {
        arena_free_list0_clone(ship_hud_archive);
        ship_hud_archive = 0;
    }
}
