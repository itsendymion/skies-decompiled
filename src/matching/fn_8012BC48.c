typedef signed char s8;

extern void *ship_hud_sprites2;
extern void *sprite_file_find_group(void *, int);

void *ship_gauge_digit_resource(s8 arg0) {
    switch (arg0) {
    case 0:
        return sprite_file_find_group(ship_hud_sprites2, 0x21);
    case 1:
        return sprite_file_find_group(ship_hud_sprites2, 0x22);
    case 2:
        return sprite_file_find_group(ship_hud_sprites2, 0x23);
    case 3:
        return sprite_file_find_group(ship_hud_sprites2, 0x24);
    case 4:
        return sprite_file_find_group(ship_hud_sprites2, 0x25);
    case 5:
        return sprite_file_find_group(ship_hud_sprites2, 0x26);
    case 6:
        return sprite_file_find_group(ship_hud_sprites2, 0x27);
    case 7:
        return sprite_file_find_group(ship_hud_sprites2, 0x28);
    case 8:
        return sprite_file_find_group(ship_hud_sprites2, 0x29);
    case 9:
        return sprite_file_find_group(ship_hud_sprites2, 0x2A);
    default:
        return sprite_file_find_group(ship_hud_sprites2, 0x21);
    }
}
