typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ShipSequenceStartShipsEntry {
    u32 resource_id;
    u32 route_id;
} ShipSequenceStartShipsEntry;

typedef struct ShipSequenceStartShipsList {
    s32 count;
    u32 state;
    ShipSequenceStartShipsEntry entries[1];
} ShipSequenceStartShipsList;

typedef struct ShipSequenceStartShipsGroup {
    u8 pad_00[0x10];
    ShipSequenceStartShipsList *list_10;
} ShipSequenceStartShipsGroup;

typedef struct ShipSequenceStartShipsResource {
    u8 pad_00[0x1D8];
    void *state_1D8;
    u8 pad_1DC[0x1F];
    u8 handled_1FB;
    u8 pad_1FC[0x70];
    u8 ready_26C;
} ShipSequenceStartShipsResource;

typedef struct ShipSequenceStartShipsShip {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    ShipSequenceStartShipsResource *resource_24;
} ShipSequenceStartShipsShip;

typedef struct ShipSequenceStartShipsOwner {
    u8 pad_000[0x1C8];
    ShipSequenceStartShipsGroup *group_1C8;
    u8 pad_1CC[0x10];
    u32 route_base_1DC;
    u8 pad_1E0[0x1C];
    s16 current_1FC;
} ShipSequenceStartShipsOwner;

extern int attached_child_state_code(ShipSequenceStartShipsResource *resource);
extern ShipSequenceStartShipsShip *field_record_spawned_object(u32 id);

void ship_sequence_start_ships(ShipSequenceStartShipsOwner *owner)
{
    ShipSequenceStartShipsList *list;
    ShipSequenceStartShipsShip *ship;
    u8 one;
    s32 limit;
    ShipSequenceStartShipsEntry *entry;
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
