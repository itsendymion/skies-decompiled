typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800E2924Resource {
    u32 pad_00;
    u32 state_04;
} Fn800E2924Resource;

typedef struct Fn800E2924Group {
    u8 pad_00[0x20];
    Fn800E2924Resource *resource_20;
} Fn800E2924Group;

typedef struct Fn800E2924Route {
    u8 pad_000[0x1C8];
    Fn800E2924Group *group_1C8;
    u8 pad_1CC[0x40];
    u32 field_20C;
    u32 field_210;
    u8 pad_214[0x4C];
    void *callback_260;
} Fn800E2924Route;

typedef struct Fn800E2924Ship {
    u8 pad_00[0x24];
    Fn800E2924Route *route_24;
} Fn800E2924Ship;

extern char lbl_802B19D4[];
extern u32 minimap_dirty;
extern short ship_map_shown;

extern Fn800E2924Ship *field_record_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void map_texture_copy_visited(Fn800E2924Route *route);
extern void render_texture_select_list(void *resource);
extern void render_texture_upload_part(int type, void *callback, u32 arg2, u32 arg3);

void map_display_switch_ship(u32 id) {
    Fn800E2924Ship *ship;
    Fn800E2924Route *route;

    ship = field_record_spawned_object(id);
    if (ship == 0) {
        debug_print_compiled_out(lbl_802B19D4, id);
    }

    route = ship->route_24;
    if (route->group_1C8->resource_20->state_04 > 2 &&
        route->callback_260 != 0) {
        map_texture_copy_visited(route);
        render_texture_select_list(route->group_1C8->resource_20);
        render_texture_upload_part(1, route->callback_260, route->field_20C,
                    route->field_210);
    }

    ship_map_shown = id;
    minimap_dirty = 0;
}
