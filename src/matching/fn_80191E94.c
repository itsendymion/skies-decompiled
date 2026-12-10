typedef unsigned char u8;

/*
 * Menu root task callback: only state 0xFF acts, marking the task for
 * deletion (flag 0x40).
 */
void field_menu_root_task(u8* task) {
    int state = task[0x19];

    if (state == 0xfe) {
        return;
    }

    /* Dead range tests kept from retail's compare tree. */
    if (state < 0xfe) {
        if (state >= 2) {
            return;
        }
        return;
    }

    if (state >= 0x100) {
        return;
    }

    task[0x18] |= 0x40;
}
