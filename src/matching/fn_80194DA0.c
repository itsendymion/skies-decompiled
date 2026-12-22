extern char game_progress[];
extern char script_byte_variables[];

int flag_40f_test(signed char);

/*
 * Five-slot availability table formation_slot_available entry 1: true only when one of
 * game flags 0x40F..0x424 is set, the ship slot byte is not 0..5, 7 or 12,
 * and party slot 0 holds member 0.
 */
int formation_crew_slot_available(void) {
    int i;
    int state;
    int enabled;

    /* flag_40f_test(i) tests game flag 0x40F + i (22 flags, likely one per crew member). */
    for (i = 0; i < 0x16; i++) {
        if (flag_40f_test((signed char)i) == 1) {
            break;
        }
    }

    if (i == 0x16) {
        return 0;
    }

    /* Signed slot byte that indexes the ship table bridge_ship_records. */
    state = *(signed char *)(script_byte_variables + 6);
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 12:
        enabled = 0;
        break;
    default:
        /* First party slot byte (member id in slot 0). */
        if (*(signed char *)(game_progress + 0x328) != 0) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        break;
    }

    return enabled == 1;
}
