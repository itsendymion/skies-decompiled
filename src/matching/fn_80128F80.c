typedef signed short s16;
typedef signed char s8;

typedef struct SharedObject SharedObject;

typedef struct RouteWarpMenuState {
    int previous_route_id;
    int route_id;
    s8 route_letter;
} RouteWarpMenuState;

extern const char ship_warp_sound_bank[];
extern const s16 ship_route_warp_table[][3];
extern const char ship_route_warp_file_format[];
extern char ship_route_warp_file[];
extern SharedObject *ship_route_warp_loader;
extern void *ship_route_warp_result;
extern void *ship_route_warp_arg;

extern void sound_track_release_until(int index);
extern void sound_bank_load_and_wait(const char *path);
extern void warp_head_parse_buffer(RouteWarpMenuState *state);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern SharedObject *stepped_loader_open_forward(const char *descriptor);
extern void stepped_loader_set_result(SharedObject *object, void *arg0, void *arg1);

void ship_route_warp_load(void) {
    RouteWarpMenuState state;
    s16 route;
    int index;

    sound_track_release_until(3);
    sound_bank_load_and_wait(ship_warp_sound_bank);
    warp_head_parse_buffer(&state);

    route = 30;
    for (index = 0; ship_route_warp_table[index][0] != -1; index++) {
        if (state.route_id == ship_route_warp_table[index][0] &&
            state.route_letter == ship_route_warp_table[index][1]) {
            route = ship_route_warp_table[index][2];
            break;
        }
    }

    fn_8025CB24(ship_route_warp_file, ship_route_warp_file_format, route);
    ship_route_warp_loader = stepped_loader_open_forward(ship_route_warp_file);
    ship_route_warp_result = 0;
    stepped_loader_set_result(ship_route_warp_loader, &ship_route_warp_result, ship_route_warp_arg);
}
