typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteObjectGroup RouteObjectGroup;
typedef struct RouteModelEntry RouteModelEntry;
typedef struct RouteModelHandle RouteModelHandle;
typedef struct RouteModelList RouteModelList;
typedef struct RouteShip RouteShip;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject* route_24;
};

struct RouteObject {
    u8 pad_000[0x17C];
    u32 ship_id_17C;
    u8 pad_180[0x48];
    RouteObjectGroup* group_1C8;
    u8 pad_1CC[4];
    RouteObject* next_1D0;
};

struct RouteObjectGroup {
    u8 pad_00[0x14];
    RouteModelList* list_14;
    u8 pad_18[0x8];
    void* model_20;
};

struct RouteModelList {
    s32 count_00;
    RouteModelEntry* entries_04[1];
};

struct RouteModelHandle {
    u8 pad_00[4];
    void* model_04;
};

struct RouteModelEntry {
    u8 pad_00[0x8];
    RouteModelHandle model_08;
};

struct RouteShip {
    u8 pad_00[0x24];
    RouteObject* route_24;
};

extern RouteShip* field_record_spawned_object(u32 id);
extern void route_task_release(RouteTask* task);
extern void texture_cache_release_list(void* model, s32 value);
extern void texture_cache_register_list(void* model);

/* Route task: links the route object into the chain of the record found by
   field_record_spawned_object(id) and registers its texture tables; state 0xFF unlinks and
   releases them. */
void battle_ship_link_route_object(RouteTask* task) {
    RouteObject* route;
    RouteShip* ship;
    RouteModelList* list;
    RouteModelEntry* entry;
    RouteModelHandle* handle;
    RouteObject* cursor;
    RouteObject* next;
    void* model;
    s32 i;

    route = task->route_24;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        ship = field_record_spawned_object(route->ship_id_17C);
        /* No owner record: tear down, state unchanged. */
        if (ship == 0) {
            route_task_release(task);
            break;
        }

        model = route->group_1C8->model_20;
        if (model != 0) {
            texture_cache_register_list(model);
        }

        list = route->group_1C8->list_14;
        for (i = 0; i < list->count_00; i++) {
            entry = list->entries_04[i];
            if (entry != 0) {
                handle = &entry->model_08;
                if (handle->model_04 != 0) {
                    texture_cache_register_list(handle);
                }
            }
        }

        /* Insert after the owner's head route object. */
        cursor = ship->route_24;
        next = cursor->next_1D0;
        cursor->next_1D0 = route;
        route->next_1D0 = next;
        task->state_19 = 0xA;
        break;

    case 0x0A:
        break;

    case 0xFF:
        ship = field_record_spawned_object(route->ship_id_17C);
        if (ship != 0) {
            cursor = ship->route_24;
            while (cursor != 0) {
                if (cursor->next_1D0 == route) {
                    cursor->next_1D0 = route->next_1D0;
                    break;
                }
                cursor = cursor->next_1D0;
            }
        }

        model = route->group_1C8->model_20;
        if (model != 0) {
            texture_cache_release_list(model, 0);
        }

        list = route->group_1C8->list_14;
        for (i = 0; i < list->count_00; i++) {
            entry = list->entries_04[i];
            if (entry != 0) {
                handle = &entry->model_08;
                if (handle->model_04 != 0) {
                    texture_cache_release_list(handle, 0);
                }
            }
        }

        route_task_release(task);
        break;
    }
}
