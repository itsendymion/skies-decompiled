typedef unsigned int u32;

extern void ship_route_transition_request_stored(void);

void route_transition_request(u32 unused) {
    (void)unused;
    ship_route_transition_request_stored();
}
