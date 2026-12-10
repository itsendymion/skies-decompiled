extern void warp_request_by_name(const char *route_name);
extern void script_set_variable15(int value);

void ship_route_warp_to_name(const char *route_name) {
    warp_request_by_name(route_name);
    script_set_variable15(40000);
}
