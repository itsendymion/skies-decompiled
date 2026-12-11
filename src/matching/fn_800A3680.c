typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct SwitchObjectsKillRestartShip SwitchObjectsKillRestartShip;

typedef struct SwitchObjectsKillRestartCallback {
    void (*call)(SwitchObjectsKillRestartShip *ship);
} SwitchObjectsKillRestartCallback;

typedef struct SwitchObjectsKillRestartState {
    u32 field_00;
    SwitchObjectsKillRestartCallback *callback_04;
} SwitchObjectsKillRestartState;

typedef struct SwitchObjectsKillRestartResource {
    u8 pad_00[0x1D8];
    SwitchObjectsKillRestartState *state_1D8;
    u8 pad_1DC[0x1F];
    u8 handled_1FB;
    u8 pad_1FC[0x70];
    u8 ready_26C;
} SwitchObjectsKillRestartResource;

struct SwitchObjectsKillRestartShip {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    SwitchObjectsKillRestartResource *resource_24;
};

typedef struct SwitchObjectsKillRestartEntry {
    u32 resource_id;
    u32 route_id;
} SwitchObjectsKillRestartEntry;

typedef struct SwitchObjectsKillRestartList {
    s32 count;
    u32 state;
    SwitchObjectsKillRestartEntry entries[1];
} SwitchObjectsKillRestartList;

typedef struct SwitchObjectsKillRestartGroup {
    u8 pad_00[0x10];
    SwitchObjectsKillRestartList *list_10;
} SwitchObjectsKillRestartGroup;

typedef struct SwitchObjectsKillRestartOwner {
    u8 pad_000[0x1C8];
    SwitchObjectsKillRestartGroup *group_1C8;
    u8 pad_1CC[0x10];
    u32 route_base_1DC;
    u8 pad_1E0[0x1C];
    u16 current_1FC;
} SwitchObjectsKillRestartOwner;

extern int attached_child_state_code(SwitchObjectsKillRestartResource *resource);
extern SwitchObjectsKillRestartShip *field_index_spawned_object(u32 id);

void switch_objects_kill_restart(SwitchObjectsKillRestartOwner *owner) {
    SwitchObjectsKillRestartList *list;
    SwitchObjectsKillRestartShip *ship;
    s32 limit;
    SwitchObjectsKillRestartEntry *entry;
    s32 i;
    u8 *route_base;
    SwitchObjectsKillRestartResource *resource;
    SwitchObjectsKillRestartState *state;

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
