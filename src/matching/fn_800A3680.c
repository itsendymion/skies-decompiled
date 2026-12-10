typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Fn800A3680Ship Fn800A3680Ship;

typedef struct Fn800A3680Callback {
    void (*call)(Fn800A3680Ship *ship);
} Fn800A3680Callback;

typedef struct Fn800A3680State {
    u32 field_00;
    Fn800A3680Callback *callback_04;
} Fn800A3680State;

typedef struct Fn800A3680Resource {
    u8 pad_00[0x1D8];
    Fn800A3680State *state_1D8;
    u8 pad_1DC[0x1F];
    u8 handled_1FB;
    u8 pad_1FC[0x70];
    u8 ready_26C;
} Fn800A3680Resource;

struct Fn800A3680Ship {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    Fn800A3680Resource *resource_24;
};

typedef struct Fn800A3680Entry {
    u32 resource_id;
    u32 route_id;
} Fn800A3680Entry;

typedef struct Fn800A3680List {
    s32 count;
    u32 state;
    Fn800A3680Entry entries[1];
} Fn800A3680List;

typedef struct Fn800A3680Group {
    u8 pad_00[0x10];
    Fn800A3680List *list_10;
} Fn800A3680Group;

typedef struct Fn800A3680Owner {
    u8 pad_000[0x1C8];
    Fn800A3680Group *group_1C8;
    u8 pad_1CC[0x10];
    u32 route_base_1DC;
    u8 pad_1E0[0x1C];
    u16 current_1FC;
} Fn800A3680Owner;

extern int attached_child_state_code(Fn800A3680Resource *resource);
extern Fn800A3680Ship *field_index_spawned_object(u32 id);

void switch_objects_kill_restart(Fn800A3680Owner *owner) {
    Fn800A3680List *list;
    Fn800A3680Ship *ship;
    s32 limit;
    Fn800A3680Entry *entry;
    s32 i;
    u8 *route_base;
    Fn800A3680Resource *resource;
    Fn800A3680State *state;

    list = owner->group_1C8->list_10;
    if (list != 0) {
        route_base = (u8 *)owner->route_base_1DC;
        entry = list->entries;
        limit = list->count;
        limit--;
        owner->current_1FC = 0;
        i = 1;
        for (; i < limit; entry++, i += 2) {
            ship = field_index_spawned_object((u32)(route_base + entry->resource_id));
            if (ship != 0) {
                resource = ship->resource_24;
                if (resource->ready_26C == 1) {
                    state = resource->state_1D8;
                    ship->state_19 = 0xFF;
                    state->callback_04->call(ship);
                    if (attached_child_state_code(resource) == 1) {
                        ship->resource_24->handled_1FB = 1;
                        ship->state_19 = 1;
                    }
                }
            }
        }
    }
}
