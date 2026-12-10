typedef signed char s8;

extern unsigned char game_progress[];

/*
 * Tints icon arg1 (colour word at arg1->+4->+0x14) by party member arg0's
 * colour byte (+0xF): green, red, purple, blue, yellow, silver (0xAARRGGBB).
 * Other values leave the tint unchanged.
 */
void field_menu_tint_icon_by_member(s8 arg0, unsigned char *arg1) {
    s8 state = *(s8 *)(game_progress + (arg0 * 0x5C) + 0xF);

    switch (state) {
    case 0:
        *(int *)(*(unsigned char **)(arg1 + 4) + 0x14) = 0xFF20FF0A;
        return;
    case 1:
        *(int *)(*(unsigned char **)(arg1 + 4) + 0x14) = 0xFFFF4020;
        return;
    case 2:
        *(int *)(*(unsigned char **)(arg1 + 4) + 0x14) = 0xFFC800FF;
        return;
    case 3:
        *(int *)(*(unsigned char **)(arg1 + 4) + 0x14) = 0xFF0096FF;
        return;
    case 4:
        *(int *)(*(unsigned char **)(arg1 + 4) + 0x14) = 0xFFFFC800;
        return;
    case 5:
        *(int *)(*(unsigned char **)(arg1 + 4) + 0x14) = 0xFFDCDCDC;
        return;
    }
}
