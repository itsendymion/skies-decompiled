typedef signed char s8;
typedef unsigned int u32;

extern void *ship_hud_sprites0;
extern void *sprite_file_find_group(void *table, u32 index);

void *ship_menu_digit_resource(s8 index)
{
    switch (index) {
    case 0:
        return sprite_file_find_group(ship_hud_sprites0, 0x15);
    case 1:
        return sprite_file_find_group(ship_hud_sprites0, 0x16);
    case 2:
        return sprite_file_find_group(ship_hud_sprites0, 0x17);
    case 3:
        return sprite_file_find_group(ship_hud_sprites0, 0x18);
    case 4:
        return sprite_file_find_group(ship_hud_sprites0, 0x19);
    case 5:
        return sprite_file_find_group(ship_hud_sprites0, 0x1A);
    case 6:
        return sprite_file_find_group(ship_hud_sprites0, 0x1B);
    case 7:
        return sprite_file_find_group(ship_hud_sprites0, 0x1C);
    case 8:
        return sprite_file_find_group(ship_hud_sprites0, 0x1D);
    case 9:
        return sprite_file_find_group(ship_hud_sprites0, 0x1E);
    default:
        return sprite_file_find_group(ship_hud_sprites0, 0x15);
    }
}
