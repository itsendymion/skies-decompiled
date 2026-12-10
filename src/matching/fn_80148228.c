typedef struct Fn80148228Path {
    char pad_000[0x24];
    char name[1];
} Fn80148228Path;

typedef struct Fn80148228ShipData {
    char pad_000[0xE8];
    void *motion;
    char pad_0EC[0xDC];
    Fn80148228Path *path;
} Fn80148228ShipData;

typedef struct Fn80148228Ship {
    char pad_000[0x24];
    Fn80148228ShipData *data;
} Fn80148228Ship;

typedef struct Fn80148228StateInner {
    Fn80148228Ship *ship_a;
    Fn80148228Ship *ship_b;
} Fn80148228StateInner;

typedef struct Fn80148228State {
    char pad_000[0x24];
    Fn80148228StateInner *inner;
} Fn80148228State;

extern Fn80148228State *ship_scene_camera;
extern char ship_route_strings[];

extern Fn80148228Ship *field_record_spawned_object(unsigned int id);
extern void debug_print_compiled_out(char *format, ...);
extern int fn_8025EF88(char *lhs, char *rhs);

/*
 * Script command (script_op_ship_bind_camera_path_ships, ship_association_reapply): binds the camera-path object
 * path_id (checked against "sb_croot") into the scene controller; the
 * first_id slot always ends cleared. 0x7FFFFFFF means "argument omitted".
 */
void ship_scene_bind_camera_path_ships(unsigned int ship_id_a, unsigned int ship_id_b) {
    char *base = ship_route_strings;
    Fn80148228Ship *ship;

    if (ship_id_b != 0x7FFFFFFFU) {
        ship = field_record_spawned_object(ship_id_b);
        ship_scene_camera->inner->ship_b = ship;
        if (ship == 0) {
            /* "Camera Path Is Not Found %d"; the report is a stub and ship stays null */
            debug_print_compiled_out(base + 0x34, ship_id_b);
        }

        /* base + 0x50 = "sb_croot" */
        if (fn_8025EF88(ship_scene_camera->inner->ship_b->data->path->name, base + 0x50) != 0) {
            /* "Not Camera Path %d - %s" */
            debug_print_compiled_out(base + 0x5C, ship_id_b, ship_scene_camera->inner->ship_b->data->path->name);
        }

        if (ship_scene_camera->inner->ship_b->data->motion == 0) {
            /* "Camera Path Motion Is Nothing %d" */
            debug_print_compiled_out(base + 0x74, ship_id_b);
        }
    } else {
        ship_scene_camera->inner->ship_b = 0;
    }

    if (ship_id_a != 0x7FFFFFFFU) {
        ship = field_record_spawned_object(ship_id_a);
        ship_scene_camera->inner->ship_a = ship;
        /* retail clears the slot when the lookup succeeds */
        if (ship != 0) {
            ship_scene_camera->inner->ship_a = 0;
        }
    }
}
