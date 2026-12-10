typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn800A3744Entry {
    u32 resource_id;
    u32 route_id;
} Fn800A3744Entry;

typedef struct Fn800A3744List {
    s32 count;
    u32 state;
    Fn800A3744Entry entries[1];
} Fn800A3744List;

typedef struct Fn800A3744Group {
    u8 pad_00[0x10];
    Fn800A3744List *list_10;
} Fn800A3744Group;

typedef struct Fn800A3744Resource {
    u8 pad_00[0x1D8];
    void *state_1D8;
    u8 pad_1DC[0x1F];
    u8 handled_1FB;
    u8 pad_1FC[0x70];
    u8 ready_26C;
} Fn800A3744Resource;

typedef struct Fn800A3744Ship {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    Fn800A3744Resource *resource_24;
} Fn800A3744Ship;

typedef struct Fn800A3744Owner {
    u8 pad_000[0x1C8];
    Fn800A3744Group *group_1C8;
    u8 pad_1CC[0x10];
    u32 route_base_1DC;
    u8 pad_1E0[0x1C];
    s16 current_1FC;
} Fn800A3744Owner;

extern int attached_child_state_code(Fn800A3744Resource *resource);
extern Fn800A3744Ship *field_index_spawned_object(u32 id);

void switch_objects_restart(Fn800A3744Owner *owner) {
    Fn800A3744List *list;
    Fn800A3744Ship *ship;
    u8 one;
    s32 limit;
    Fn800A3744Entry *entry;
    s32 i;
    u8 *route_base;

    list = owner->group_1C8->list_10;
    if (list != 0) {
        route_base = (u8 *)owner->route_base_1DC;
        entry = list->entries;
        limit = list->count;
        limit--;
        owner->current_1FC = 0;
        one = 1;
        i = 1;
        for (; i < limit; entry++, i += 2) {
            ship = field_index_spawned_object((u32)(route_base + entry->resource_id));
            if (ship != 0) {
                if (ship->resource_24->ready_26C == 1 &&
                    attached_child_state_code(ship->resource_24) == 1) {
                    ship->resource_24->handled_1FB = one;
                    ship->state_19 = one;
                }
            }
        }
    }
}
