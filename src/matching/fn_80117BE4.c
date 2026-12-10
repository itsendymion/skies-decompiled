typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Resource {
    char pad_00[8];
    u32 id;
    char pad_0C[6];
    u16 type;
    char pad_14[4];
    float *position;
} Resource;
typedef struct Selection {
    Resource *current_primary, *previous_primary;
    Resource *current_secondary, *previous_secondary;
} Selection;
typedef struct Route {
    char pad_00[0x38];
    float position[3];
    char pad_44[0x180];
    Selection *selection;
    struct { u32 unknown, id; } *excluded;
} Route;
extern int ship_special_volume_types[8];
extern Resource *player_special_volume;
extern Resource *player_examined_volume;
extern int player_script_held;
extern Resource *collision_list_touch_notify(void *);
extern Resource *collision_list_notify_next(void *, Resource *);
extern int script_entry_test_number(u32);
extern void script_entry_select_number(u32);
extern float geometry_points_distance(float *, float *);
extern int player_climb_end_at_volume(Route *, Resource *);
extern int player_climb_begin(Route *, Resource *);

static inline int special_type(Resource *resource) {
    int found = 0;
    int *type = ship_special_volume_types;
    int i;
    for (i = 0; i < 8; i++, type++) {
        if (resource->type == *type) {
            player_special_volume = resource;
            found = 1;
            break;
        }
    }
    return found;
}
static inline int primary_eligible(Resource *resource) {
    if (special_type(resource) == 1 ||
        (resource->id >= 6000 && resource->id <= 6999 &&
         script_entry_test_number(resource->id) == 1)) {
        return 1;
    }
    return 0;
}
static inline int secondary_eligible(Resource *resource) {
    if (special_type(resource) == 1 ||
        (resource->id >= 3000 && resource->id <= 4999 &&
         script_entry_test_number(resource->id) == 1)) {
        return 1;
    }
    return 0;
}
int field_ship_nearest_target(int mode, Route *route, void *list) {
    Resource *resource;
    Resource *best = 0;
    float best_distance;
    resource = collision_list_touch_notify(list);
    if (resource != 0) {
        do {
            int eligible;
            if (mode == 0) {
                eligible = primary_eligible(resource);
            } else {
                eligible = secondary_eligible(resource);
            }
            if (eligible != 0 && resource->id != route->excluded->id) {
                float distance = geometry_points_distance(route->position, resource->position);
                if (best == 0 || best_distance > distance) {
                    best = resource;
                    best_distance = distance;
                }
            }
            resource = collision_list_notify_next(list, resource);
        } while (resource != 0);
        if (best != 0) {
            if (script_entry_test_number(best->id) == 1) {
                script_entry_select_number(best->id);
                player_script_held = 1;
                if (mode == 1) {
                    player_examined_volume = best;
                }
            }
            if (mode == 0) {
                if (primary_eligible(best) == 1 && player_climb_end_at_volume(route, best) != 1) {
                    return 0;
                }
            } else {
                if (secondary_eligible(best) == 1 && player_climb_begin(route, best) != 1) {
                    return 0;
                }
            }
            if (mode == 0) {
                route->selection->previous_primary = best;
            } else {
                route->selection->previous_secondary = best;
            }
        }
        if (mode == 0) {
            route->selection->current_primary = best;
        } else {
            route->selection->current_secondary = best;
        }
        return 1;
    }
    if (mode == 0) {
        route->selection->current_primary = 0;
    } else {
        route->selection->current_secondary = 0;
    }
    return 0;
}
