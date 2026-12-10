extern char game_progress[];
extern char script_byte_variables[];

/*
 * Availability predicate: false when the ship slot byte is 0..4 or 12,
 * otherwise true exactly when party slot 0 holds member 0.
 */
int field_menu_ship_target_available(void) {
    int state = *(signed char *)(script_byte_variables + 6);

    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 12:
        return 0;
    }

    return !*(signed char *)(game_progress + 0x328);
}
