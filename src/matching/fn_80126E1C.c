/* Sets byte +0x07 of a route record (ship_selector_update_work_record passes 0). */
void ship_route_record_set_byte_07(unsigned char *arg0, unsigned char arg1) {
    arg0[7] = arg1;
}
