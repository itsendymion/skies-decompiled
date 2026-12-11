typedef unsigned int u32;
typedef unsigned short u16;

typedef struct ActorFindByIdObj {
    char pad_00[0x24];
    void* route_24;
} ActorFindByIdObj;

extern void* player_actor;
extern ActorFindByIdObj* field_index_spawned_object(u32 id);

/*
 * Looks up an actor by 16-bit id: 0xFFFF is the player (player_actor),
 * otherwise the +0x24 object of field_index_spawned_object(id), or 0.
 */
void* actor_find_by_id(u32 id) {
    ActorFindByIdObj* obj;
    void* route;

    id = (u16)id;
    if (id == 0xFFFF) {
        return player_actor;
    }

    obj = field_index_spawned_object(id);
    if (obj != 0) {
        route = obj->route_24;
        if (route != 0) {
            return route;
        }
    }

    return 0;
}
