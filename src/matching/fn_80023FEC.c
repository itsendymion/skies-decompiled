typedef signed short s16;

extern void *lbl_8034762C;
extern void *sprite_file_find_group(void *table, unsigned int index);

void *battle_hud_digit_resource(int value) {
    switch ((s16)value) {
    case 0:
        return sprite_file_find_group(lbl_8034762C, 7);
    case 1:
        return sprite_file_find_group(lbl_8034762C, 8);
    case 2:
        return sprite_file_find_group(lbl_8034762C, 9);
    case 3:
        return sprite_file_find_group(lbl_8034762C, 0xA);
    case 4:
        return sprite_file_find_group(lbl_8034762C, 0xB);
    case 5:
        return sprite_file_find_group(lbl_8034762C, 0xC);
    case 6:
        return sprite_file_find_group(lbl_8034762C, 0xD);
    case 7:
        return sprite_file_find_group(lbl_8034762C, 0xE);
    case 8:
        return sprite_file_find_group(lbl_8034762C, 0xF);
    case 9:
        return sprite_file_find_group(lbl_8034762C, 0x10);
    case -1:
        return sprite_file_find_group(lbl_8034762C, 0x11);
    default:
        return sprite_file_find_group(lbl_8034762C, 7);
    }
}
