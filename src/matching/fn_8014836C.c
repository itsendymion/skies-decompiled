typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipLinkToRoutePath {
    char pad_000[0x84];
    void *linked_ship;
} ShipLinkToRoutePath;

typedef struct ShipLinkToRouteShipData {
    char pad_000[0xE8];
    void *motion;
    char pad_0EC[0xF8];
    ShipLinkToRoutePath *path;
} ShipLinkToRouteShipData;

typedef struct ShipLinkToRouteShip {
    char pad_000[0x24];
    ShipLinkToRouteShipData *data;
} ShipLinkToRouteShip;

typedef struct ShipLinkToRouteStateInner {
    ShipLinkToRouteShip *ship_a;
    ShipLinkToRouteShip *ship_b;
} ShipLinkToRouteStateInner;

typedef struct ShipLinkToRouteState {
    char pad_000[0x24];
    ShipLinkToRouteStateInner *inner;
} ShipLinkToRouteState;

extern ShipLinkToRouteState *ship_scene_camera;
extern char ship_route_strings[];
extern ShipLinkToRouteShip *field_record_spawned_object(u32 id);
extern void ship_entry_register_value(u16 id, ShipLinkToRouteShipData *data);

void ship_link_to_route(u32 first_id, u32 second_id)
{
    char *base = ship_route_strings;
    ShipLinkToRouteShip *linked_ship;
    ShipLinkToRouteShip *ship;

    linked_ship = field_record_spawned_object(second_id);
    if (linked_ship == 0) {
        extern void debug_print_compiled_out(char *format, u16 value, ...);
        debug_print_compiled_out(base + 0x98, (u16)first_id);
    }

    if ((u16)first_id != 0xFFFE) {
        ship = field_record_spawned_object((u16)first_id);
        if (ship == 0) {
            extern void debug_print_compiled_out(char *format, u16 value, ...);
            debug_print_compiled_out(base + 0xB0, (u16)first_id);
        }
        ship->data->path->linked_ship = linked_ship;
        ship_entry_register_value((u16)first_id, linked_ship->data);
    } else {
        ship_scene_camera->inner->ship_b = linked_ship;
        ship_scene_camera->inner->ship_a = 0;
        if (ship_scene_camera->inner->ship_b->data->motion == 0) {
            extern void debug_print_compiled_out(char *format, ...);
            debug_print_compiled_out(base + 0x74, second_id);
        }
    }
}
