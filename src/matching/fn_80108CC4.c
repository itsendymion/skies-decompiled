typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteNode RouteNode;
typedef struct GlobalRouteState GlobalRouteState;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject* route_24;
};

struct RouteObject {
    u8 pad_00[0x17A];
    u16 id_17A;
    u8 pad_17C[0x40];
    void* list_1BC;
};

struct RouteNode {
    u8 pad_00[0x8];
    u32 id_08;
};

struct GlobalRouteState {
    u8 pad_00[0x17A];
    u16 id_17A;
};

extern GlobalRouteState* player_actor;

extern void route_task_release(RouteTask* task);
extern void script_entry_select_number(u16 id);
extern RouteNode* collision_list_notify_next(void* list, RouteNode* node);
extern RouteNode* collision_list_touch_notify(void* list);

/*
 * "salout" handler (lbl_802E2888): while the player (player_actor) is a peer of
 * this route's node, stay in state 0xA; when it leaves, select the route id
 * through script_entry_select_number and return to state 0.
 */
void salout_handler_task(RouteTask* task) {
    RouteNode* node;
    s32 found;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        if (player_actor == 0) {
            break;
        }

        node = collision_list_touch_notify(task->route_24->list_1BC);
        if (node == 0) {
            break;
        }

        do {
            if (player_actor->id_17A == node->id_08) {
                task->state_19 = 0xA;
            }
            node = collision_list_notify_next(task->route_24->list_1BC, node);
        } while (node != 0);
        break;

    /* Player was in contact: check whether it still is. */
    case 0xA:
        if (player_actor == 0) {
            break;
        }

        found = 0;
        node = collision_list_touch_notify(task->route_24->list_1BC);
        if (node != 0) {
            do {
                if (player_actor->id_17A == node->id_08) {
                    found = 1;
                }
                node = collision_list_notify_next(task->route_24->list_1BC, node);
            } while (node != 0);
        }

        if (found == 0) {
            /* Player left: trigger this route's id. */
            script_entry_select_number(task->route_24->id_17A);
            task->state_19 = 0;
        }
        break;

    case 0xFF:
        /* Route-task teardown. */
        route_task_release(task);
        break;
    }
}
