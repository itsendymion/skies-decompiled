typedef unsigned char u8;
typedef signed char s8;

typedef struct ShipCommandWheelReplaceResourcesInner {
    u8 pad_00[4];
    s8 field_04;
    u8 field_05;
    u8 pad_06[0x59];
    s8 field_5f[8];
} ShipCommandWheelReplaceResourcesInner;

typedef struct ShipCommandWheelReplaceResourcesRoot {
    u8 pad_00[0x24];
    ShipCommandWheelReplaceResourcesInner *inner;
    void **resources;
} ShipCommandWheelReplaceResourcesRoot;

extern ShipCommandWheelReplaceResourcesRoot *ship_command_wheel;
extern void *ship_hud_sprites2;

extern void *sprite_file_find_group(void *table, int index);
extern void sprite_arena_release(void *allocation);
extern void ship_command_wheel_layout(void);

void ship_command_wheel_replace_resources(void) {
    int i;
    void *resource;

    for (i = 0; i < 8; i++) {
        if (ship_command_wheel->inner->field_5f[i] == 1) {
            sprite_arena_release(ship_command_wheel->resources[i]);
            switch (i) {
            case 0:
                resource = sprite_file_find_group(ship_hud_sprites2, 16);
                break;
            case 1:
                resource = sprite_file_find_group(ship_hud_sprites2, 14);
                break;
            case 2:
                resource = sprite_file_find_group(ship_hud_sprites2, 12);
                break;
            case 3:
                resource = sprite_file_find_group(ship_hud_sprites2, 11);
                break;
            case 4:
                resource = sprite_file_find_group(ship_hud_sprites2, 15);
                break;
            case 5:
                resource = sprite_file_find_group(ship_hud_sprites2, 13);
                break;
            case 6:
                if (ship_command_wheel->inner->field_04 == 0) {
                    resource = sprite_file_find_group(ship_hud_sprites2, 0x8C);
                } else {
                    resource = sprite_file_find_group(ship_hud_sprites2, 0x8D);
                }
                break;
            case 7:
                resource = sprite_file_find_group(ship_hud_sprites2, 17);
                break;
            default:
                resource = sprite_file_find_group(ship_hud_sprites2, 17);
                break;
            }
            ship_command_wheel->resources[i] = resource;
            ship_command_wheel_layout();
        }
    }

    ship_command_wheel->inner->field_05 = 1;
}
