typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn801497CCEntry {
    u32 resource_id;
    u32 route_id;
} Fn801497CCEntry;

typedef struct Fn801497CCList {
    s32 count;
    u32 state;
    Fn801497CCEntry entries[1];
} Fn801497CCList;

typedef struct Fn801497CCGroup {
    u8 pad_00[0x10];
    Fn801497CCList *list_10;
} Fn801497CCGroup;

typedef struct Fn801497CCResource {
    u8 pad_00[0x1D8];
    void *state_1D8;
    u8 pad_1DC[0x1F];
    u8 handled_1FB;
    u8 pad_1FC[0x70];
    u8 ready_26C;
} Fn801497CCResource;

typedef struct Fn801497CCShip {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    Fn801497CCResource *resource_24;
} Fn801497CCShip;

typedef struct Fn801497CCOwner {
    u8 pad_000[0x1C8];
    Fn801497CCGroup *group_1C8;
    u8 pad_1CC[0x10];
    u32 route_base_1DC;
    u8 pad_1E0[0x1C];
    s16 current_1FC;
} Fn801497CCOwner;

extern int attached_child_state_code(Fn801497CCResource *resource);
extern Fn801497CCShip *field_record_spawned_object(u32 id);

void ship_sequence_start_ships(Fn801497CCOwner *owner)
{
    Fn801497CCList *list;
    Fn801497CCShip *ship;
    u8 one;
    s32 limit;
    Fn801497CCEntry *entry;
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
            ship = field_record_spawned_object((u32)(route_base + entry->resource_id));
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
