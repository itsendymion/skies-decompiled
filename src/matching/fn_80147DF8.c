extern void warp_request_by_name(const char *label);
extern void script_set_variable15(int value);
extern char ship_route_warp_name[];

/*
 * Script command (script_op_warp_me099a): schedules a route warp to "me099a.sct"
 * and publishes selection value 40000.
 */
void ship_route_warp_me099a(void) {
    warp_request_by_name(ship_route_warp_name);
    script_set_variable15(40000);
}
