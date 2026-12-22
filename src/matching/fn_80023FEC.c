typedef signed short s16;

extern void *party_window_sprites;
extern void *sprite_file_find_group(void *table, unsigned int index);

void *battle_hud_digit_resource(int value) {
    switch ((s16)value) {
    case 0:
        return sprite_file_find_group(party_window_sprites, 7);
    case 1:
        return sprite_file_find_group(party_window_sprites, 8);
    case 2:
        return sprite_file_find_group(party_window_sprites, 9);
    case 3:
        return sprite_file_find_group(party_window_sprites, 0xA);
    case 4:
        return sprite_file_find_group(party_window_sprites, 0xB);
    case 5:
        return sprite_file_find_group(party_window_sprites, 0xC);
    case 6:
        return sprite_file_find_group(party_window_sprites, 0xD);
    case 7:
        return sprite_file_find_group(party_window_sprites, 0xE);
    case 8:
        return sprite_file_find_group(party_window_sprites, 0xF);
    case 9:
        return sprite_file_find_group(party_window_sprites, 0x10);
    case -1:
        return sprite_file_find_group(party_window_sprites, 0x11);
    default:
        return sprite_file_find_group(party_window_sprites, 7);
    }
}
