typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct SwitchObjectsRestartEntry {
    u32 resource_id;
    u32 route_id;
} SwitchObjectsRestartEntry;

typedef struct SwitchObjectsRestartList {
    s32 count;
    u32 state;
    SwitchObjectsRestartEntry entries[1];
} SwitchObjectsRestartList;

typedef struct SwitchObjectsRestartGroup {
    u8 pad_00[0x10];
    SwitchObjectsRestartList *list_10;
} SwitchObjectsRestartGroup;

typedef struct SwitchObjectsRestartResource {
    u8 pad_00[0x1D8];
    void *state_1D8;
    u8 pad_1DC[0x1F];
    u8 handled_1FB;
    u8 pad_1FC[0x70];
    u8 ready_26C;
} SwitchObjectsRestartResource;

typedef struct SwitchObjectsRestartShip {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    SwitchObjectsRestartResource *resource_24;
} SwitchObjectsRestartShip;

typedef struct SwitchObjectsRestartOwner {
    u8 pad_000[0x1C8];
    SwitchObjectsRestartGroup *group_1C8;
    u8 pad_1CC[0x10];
    u32 route_base_1DC;
    u8 pad_1E0[0x1C];
    s16 current_1FC;
} SwitchObjectsRestartOwner;

extern int attached_child_state_code(SwitchObjectsRestartResource *resource);
extern SwitchObjectsRestartShip *field_index_spawned_object(u32 id);

void switch_objects_restart(SwitchObjectsRestartOwner *owner) {
    SwitchObjectsRestartList *list;
    SwitchObjectsRestartShip *ship;
    u8 one;
    s32 limit;
    SwitchObjectsRestartEntry *entry;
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
