typedef signed short s16;
typedef unsigned int u32;

extern void* field_menu_sprites;
extern u32 sprite_file_find_group(void*, int);

u32 sequence_panel_digit_group(s16 selection)
{
    switch (selection) {
    case 0:
        return sprite_file_find_group(field_menu_sprites, 4);
    case 1:
        return sprite_file_find_group(field_menu_sprites, 5);
    case 2:
        return sprite_file_find_group(field_menu_sprites, 6);
    case 3:
        return sprite_file_find_group(field_menu_sprites, 7);
    case 4:
        return sprite_file_find_group(field_menu_sprites, 8);
    case 5:
        return sprite_file_find_group(field_menu_sprites, 9);
    case 6:
        return sprite_file_find_group(field_menu_sprites, 10);
    case 7:
        return sprite_file_find_group(field_menu_sprites, 11);
    case 8:
        return sprite_file_find_group(field_menu_sprites, 12);
    case 9:
        return sprite_file_find_group(field_menu_sprites, 13);
    case -1:
        return sprite_file_find_group(field_menu_sprites, 4);
    default:
        return sprite_file_find_group(field_menu_sprites, 4);
    }
}
