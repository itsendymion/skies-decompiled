typedef signed char s8;

extern s8 ship_cannon_records[];

/*
 * Classifies a ship item id: ship weapons 0x190..0x1B7 return their weapon type
 * (0 main cannon, 1 secondary cannon, 2 torpedo, 3 special); ids 0x1B8..0x1DF
 * return -1; anything else -2.
 */
int field_menu_classify_ship_item(int arg0) {
    if (arg0 >= 0x190 && arg0 <= 0x1B7) {
        /* Byte +0x12 of 0x24-byte record (arg0 - 0x190): 0x190 * 0x24 - 0x12 = 0x382E. */
        return ship_cannon_records[(arg0 * 0x24) - 0x382E];
    }

    if (arg0 >= 0x1B8 && arg0 <= 0x1DF) {
        return -1;
    }

    return -2;
}
