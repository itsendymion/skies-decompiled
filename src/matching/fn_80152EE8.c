/* Sets word +0x48 of a cannon display control (ship_gun_turret_task passes `enabled`). */
void ship_cannon_display_set_enabled(int *arg0, int arg1) {
    arg0[0x12] = arg1;
}
