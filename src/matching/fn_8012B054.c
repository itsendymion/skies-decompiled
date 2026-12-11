typedef unsigned char u8;

typedef struct ShipStatusGaugeTaskRoot {
    u8 pad_00[0x18];
    u8 field_18;
    char field_19;
    u8 pad_1a[0x0e];
    void *field_28;
} ShipStatusGaugeTaskRoot;

extern ShipStatusGaugeTaskRoot *ship_status_gauge;
extern void *ship_hud_sprites2;

extern void *arena_allocate_tracked(int size);
extern unsigned int sprite_file_find_group(void *table, int index);
extern int ship_status_gauge_state_step(void);

void ship_status_gauge_task(ShipStatusGaugeTaskRoot *root) {
    switch (root->field_19) {
    case 0:
    case 254:
        ship_status_gauge->field_28 = arena_allocate_tracked(0x24);
        ((unsigned int *)ship_status_gauge->field_28)[0] = sprite_file_find_group(ship_hud_sprites2, 8);
        ((unsigned int *)ship_status_gauge->field_28)[1] = sprite_file_find_group(ship_hud_sprites2, 0);
        ((unsigned int *)ship_status_gauge->field_28)[2] = sprite_file_find_group(ship_hud_sprites2, 1);
        ((unsigned int *)ship_status_gauge->field_28)[3] = sprite_file_find_group(ship_hud_sprites2, 2);
        ((unsigned int *)ship_status_gauge->field_28)[4] = sprite_file_find_group(ship_hud_sprites2, 3);
        ((unsigned int *)ship_status_gauge->field_28)[5] = sprite_file_find_group(ship_hud_sprites2, 4);
        ((unsigned int *)ship_status_gauge->field_28)[6] = sprite_file_find_group(ship_hud_sprites2, 5);
        ((unsigned int *)ship_status_gauge->field_28)[7] = sprite_file_find_group(ship_hud_sprites2, 6);
        ((unsigned int *)ship_status_gauge->field_28)[8] = sprite_file_find_group(ship_hud_sprites2, 7);
        root->field_19 = 1;
        break;
    case 1:
        if (ship_status_gauge_state_step() == 0) {
            root->field_19 = 2;
        }
        break;
    case 2:
        root->field_19 = (u8)-1;
        break;
    case 255:
        root->field_18 |= 0x40;
        break;
    }
}
