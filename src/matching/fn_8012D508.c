typedef unsigned char u8;
typedef signed char s8;

typedef struct ShipCommandWheelSelectPairInner {
    u8 field_00;
    u8 field_01;
    u8 pad_02[2];
    s8 field_04;
    u8 field_05;
    s8 field_06;
    u8 pad_07[0x49];
    int field_50;
    float field_54;
    float field_58;
    u8 field_5c;
    u8 field_5d;
    u8 pad_5e;
    s8 field_5f[8];
} ShipCommandWheelSelectPairInner;

typedef struct ShipCommandWheelSelectPairRoot {
    u8 pad_00[0x24];
    ShipCommandWheelSelectPairInner *inner;
    void **resources;
} ShipCommandWheelSelectPairRoot;

extern ShipCommandWheelSelectPairRoot *ship_command_wheel;
extern void *ship_hud_sprites2;
extern const float lbl_8034A430;
extern const float lbl_8034A434;

extern void *sprite_file_find_group(void *table, int index);

void ship_command_wheel_select_pair(int arg0) {
    ShipCommandWheelSelectPairRoot *root = ship_command_wheel;
    s8 state = root->inner->field_5c - arg0;

    root->inner->field_5d = state;
    switch (state) {
    case 0:
        ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x19);
        ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x32);
        break;
    case 1:
        ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x17);
        ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x30);
        break;
    case 2:
        ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x15);
        ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x2e);
        break;
    case 3:
        ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x14);
        ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x2d);
        break;
    case 4:
        ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x18);
        ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x31);
        break;
    case 5:
        ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x16);
        ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x2f);
        break;
    case 6:
        if (ship_command_wheel->inner->field_04 == 0) {
            ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x8e);
            ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x90);
        } else {
            ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x8f);
            ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x90);
        }
        break;
    case 7:
        ship_command_wheel->resources[0x34 / 4] = sprite_file_find_group(ship_hud_sprites2, 0x1a);
        ship_command_wheel->resources[0x3c / 4] = sprite_file_find_group(ship_hud_sprites2, 0x33);
        break;
    }

    ship_command_wheel->inner->field_54 = lbl_8034A430;
    ship_command_wheel->inner->field_58 = lbl_8034A434;
}
