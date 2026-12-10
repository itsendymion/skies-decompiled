typedef signed short s16;
typedef unsigned int u32;

extern void* lbl_803470EC;
extern u32 sprite_file_find_group(void*, int);

u32 sequence_panel_digit_group(s16 selection)
{
    switch (selection) {
    case 0:
        return sprite_file_find_group(lbl_803470EC, 4);
    case 1:
        return sprite_file_find_group(lbl_803470EC, 5);
    case 2:
        return sprite_file_find_group(lbl_803470EC, 6);
    case 3:
        return sprite_file_find_group(lbl_803470EC, 7);
    case 4:
        return sprite_file_find_group(lbl_803470EC, 8);
    case 5:
        return sprite_file_find_group(lbl_803470EC, 9);
    case 6:
        return sprite_file_find_group(lbl_803470EC, 10);
    case 7:
        return sprite_file_find_group(lbl_803470EC, 11);
    case 8:
        return sprite_file_find_group(lbl_803470EC, 12);
    case 9:
        return sprite_file_find_group(lbl_803470EC, 13);
    case -1:
        return sprite_file_find_group(lbl_803470EC, 4);
    default:
        return sprite_file_find_group(lbl_803470EC, 4);
    }
}
