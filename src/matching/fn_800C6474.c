typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FloorFlagTriggerTaskGlobal {
    u8 pad_00[0x38];
    f32 value_38;
    f32 value_3C;
    f32 value_40;
} FloorFlagTriggerTaskGlobal;

typedef struct FloorFlagTriggerTaskRoute {
    u8 pad_00[0x1B8];
    void *resource_1B8;
    u8 pad_1BC[0x80];
    u32 flags_23C;
} FloorFlagTriggerTaskRoute;

typedef struct FloorFlagTriggerTaskObject {
    u8 pad_00[0x19];
    u8 status_19;
    u8 pad_1A[0xA];
    FloorFlagTriggerTaskRoute *route_24;
} FloorFlagTriggerTaskObject;

extern FloorFlagTriggerTaskGlobal *player_actor;
extern int player_ship_placed;
extern u32 event_flag_bits[];
extern u32 actor_poll_sync_record(FloorFlagTriggerTaskRoute *route);
extern int floor_flag_trigger_setup(FloorFlagTriggerTaskRoute *route);
extern int ground_floor_position(const f32 *vector, void *resource);
extern void arena_free_list0_clone(void *resource);
extern void route_task_release(FloorFlagTriggerTaskObject *object);

void floor_flag_trigger_task(FloorFlagTriggerTaskObject *object)
{
    FloorFlagTriggerTaskRoute *route = object->route_24;
    u32 route_state = actor_poll_sync_record(route);

    switch (object->status_19) {
    case 0:
    case 1:
    case 0xFE:
        if (player_actor == 0 || player_ship_placed == 0) {
            object->status_19 = 1;
            break;
        }
    case 2:
        if (floor_flag_trigger_setup(route) != 0) {
            if (route_state == 2) {
                object->status_19 = 5;
            } else {
                object->status_19 = 3;
            }
        } else {
            object->status_19 = 6;
        }
        break;
    case 3:
        if (route_state == 2) {
            object->status_19 = 5;
        } else {
            f32 vector[3];
            route_state = 0;

            vector[0] = player_actor->value_38;
            vector[1] = player_actor->value_3C;
            vector[2] = player_actor->value_40;
            if (ground_floor_position(vector, route->resource_1B8) != 0) {
                u32 *table = event_flag_bits;

                route_state = 1;
                table[route->flags_23C >> 5] |=
                    1 << (route->flags_23C & 0x1F);
            }
            if ((int)route_state != 0) {
                object->status_19 = 4;
            }
        }
        break;
    case 4:
        if (route_state == 2) {
            object->status_19 = 5;
        } else {
            f32 vector[3];

            vector[0] = player_actor->value_38;
            vector[1] = player_actor->value_3C;
            vector[2] = player_actor->value_40;
            route_state = 0;
            if (ground_floor_position(vector, route->resource_1B8) == 0) {
                route_state = 1;
            }
            if ((int)route_state != 0) {
                object->status_19 = 3;
            }
        }
        break;
    case 5:
        {
            int active = event_flag_bits[route->flags_23C >> 5] &
                         (1 << (route->flags_23C & 0x1F));
            active = (u32)(-active | active) >> 31;

            if (active == 0 && route_state == 1) {
                f32 vector[3];
                route_state = 0;

                vector[0] = player_actor->value_38;
                vector[1] = player_actor->value_3C;
                vector[2] = player_actor->value_40;
                if (ground_floor_position(vector, route->resource_1B8) != 0) {
                    u32 *table = event_flag_bits;

                    route_state = 1;
                    table[route->flags_23C >> 5] |=
                        1 << (route->flags_23C & 0x1F);
                }
                if ((int)route_state != 0) {
                    object->status_19 = 4;
                } else {
                    object->status_19 = 3;
                }
            }
        }
        break;
    case 6:
        break;
    default:
        if (route->resource_1B8 != 0) {
            arena_free_list0_clone(route->resource_1B8);
            route->resource_1B8 = 0;
        }
        route_task_release(object);
        break;
    }
}
