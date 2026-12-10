typedef signed short s16;
typedef unsigned int u32;

extern void* field_menu_sprites3;
extern u32 sprite_file_find_group(void*, int);

u32 sequence_panel_digit_group_second(s16 selection)
{
    switch (selection) {
    case 0:
        return sprite_file_find_group(field_menu_sprites3, 5);
    case 1:
        return sprite_file_find_group(field_menu_sprites3, 6);
    case 2:
        return sprite_file_find_group(field_menu_sprites3, 7);
    case 3:
        return sprite_file_find_group(field_menu_sprites3, 8);
    case 4:
        return sprite_file_find_group(field_menu_sprites3, 9);
    case 5:
        return sprite_file_find_group(field_menu_sprites3, 10);
    case 6:
        return sprite_file_find_group(field_menu_sprites3, 11);
    case 7:
        return sprite_file_find_group(field_menu_sprites3, 12);
    case 8:
        return sprite_file_find_group(field_menu_sprites3, 13);
    case 9:
        return sprite_file_find_group(field_menu_sprites3, 14);
    case -1:
        return sprite_file_find_group(field_menu_sprites3, 5);
    default:
        return sprite_file_find_group(field_menu_sprites3, 5);
    }
}
