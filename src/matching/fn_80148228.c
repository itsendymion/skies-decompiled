typedef struct ShipSceneBindCameraPathShipsPath {
    char pad_000[0x24];
    char name[1];
} ShipSceneBindCameraPathShipsPath;

typedef struct ShipSceneBindCameraPathShipsShipData {
    char pad_000[0xE8];
    void *motion;
    char pad_0EC[0xDC];
    ShipSceneBindCameraPathShipsPath *path;
} ShipSceneBindCameraPathShipsShipData;

typedef struct ShipSceneBindCameraPathShipsShip {
    char pad_000[0x24];
    ShipSceneBindCameraPathShipsShipData *data;
} ShipSceneBindCameraPathShipsShip;

typedef struct ShipSceneBindCameraPathShipsStateInner {
    ShipSceneBindCameraPathShipsShip *ship_a;
    ShipSceneBindCameraPathShipsShip *ship_b;
} ShipSceneBindCameraPathShipsStateInner;

typedef struct ShipSceneBindCameraPathShipsState {
    char pad_000[0x24];
    ShipSceneBindCameraPathShipsStateInner *inner;
} ShipSceneBindCameraPathShipsState;

extern ShipSceneBindCameraPathShipsState *ship_scene_camera;
extern char ship_route_strings[];

extern ShipSceneBindCameraPathShipsShip *field_record_spawned_object(unsigned int id);
extern void debug_print_compiled_out(char *format, ...);
extern int fn_8025EF88(char *lhs, char *rhs);

/*
 * Script command (script_op_ship_bind_camera_path_ships, ship_association_reapply): binds the camera-path object
 * path_id (checked against "sb_croot") into the scene controller; the
 * first_id slot always ends cleared. 0x7FFFFFFF means "argument omitted".
 */
void ship_scene_bind_camera_path_ships(unsigned int ship_id_a, unsigned int ship_id_b) {
    char *base = ship_route_strings;
    ShipSceneBindCameraPathShipsShip *ship;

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
