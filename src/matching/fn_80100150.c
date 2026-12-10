typedef struct RouteWarpMenuState RouteWarpMenuState;

extern char warp_name[];

extern void warp_head_name_parse(RouteWarpMenuState* state, char* route);

void warp_head_parse_buffer(RouteWarpMenuState* state) {
    warp_head_name_parse(state, warp_name);
}
