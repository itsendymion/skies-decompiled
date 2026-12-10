typedef signed int s32;

typedef void (*Callback)(void);

typedef struct CallbackPair {
    Callback primary;
    Callback secondary;
} CallbackPair;

typedef struct RouteData {
    unsigned char state_000[0x260];
    Callback callbacks[48];
} RouteData;

typedef struct RouteOwner {
    unsigned char state_000[0x1D8];
    RouteData *route_data;
} RouteOwner;

extern CallbackPair actor_message_table[];

void script_handler_install(RouteOwner *owner, s32 route, Callback callback)
{
    RouteData *route_data = owner->route_data;

    if (callback == 0) {
        route_data->callbacks[route] = actor_message_table[route].primary;
        return;
    }

    if (route_data == 0) {
        return;
    }

    if (route == 13) {
        route_data->callbacks[47] = callback;
        return;
    }

    if (route == 2 || route >= 47) {
        return;
    }

    route_data->callbacks[route] = callback;
}
