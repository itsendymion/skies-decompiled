typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed short s16;

typedef struct SwitchObjectsAdvanceTwinEntry {
    u32 resource_id;
    u32 route_id;
} SwitchObjectsAdvanceTwinEntry;

typedef struct SwitchObjectsAdvanceTwinList {
    s32 count;
    u32 state;
    SwitchObjectsAdvanceTwinEntry entries[1];
} SwitchObjectsAdvanceTwinList;

typedef struct SwitchObjectsAdvanceTwinGroup {
    u8 pad_00[0x10];
    SwitchObjectsAdvanceTwinList *list_10;
} SwitchObjectsAdvanceTwinGroup;

typedef struct SwitchObjectsAdvanceTwinResource {
    u8 pad_00[0x1FA];
    u8 handled_1FA;
    u8 pad_1FB[0x71];
    u8 ready_26C;
} SwitchObjectsAdvanceTwinResource;

typedef struct SwitchObjectsAdvanceTwinShip {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    SwitchObjectsAdvanceTwinResource *resource_24;
} SwitchObjectsAdvanceTwinShip;

typedef struct SwitchObjectsAdvanceTwinOwner {
    u8 pad_000[0x1C8];
    SwitchObjectsAdvanceTwinGroup *group_1C8;
    u8 pad_1CC[0x10];
    u32 route_base_1DC;
    u8 pad_1E0[0x1C];
    s16 current_1FC;
    s16 limit_1FE;
} SwitchObjectsAdvanceTwinOwner;

extern int __cntlzw(u32 value);
extern SwitchObjectsAdvanceTwinShip *field_index_spawned_object(u32 id);

s32 switch_objects_advance_twin(SwitchObjectsAdvanceTwinOwner *owner) {
    s32 limit;
    SwitchObjectsAdvanceTwinEntry *entry;
    u8 *route_base;
    SwitchObjectsAdvanceTwinList *list;
    s32 i;
    SwitchObjectsAdvanceTwinShip *ship;
    SwitchObjectsAdvanceTwinResource *resource;
    u32 active;

    list = owner->group_1C8->list_10;
    if (list == 0) {
        return 0;
    }

    entry = list->entries;
    route_base = (u8 *)owner->route_base_1DC;
    i = 1;
    limit = list->count - 1;
    for (; i < limit; entry++, i += 2) {
        u32 offset = entry->resource_id;

        if (offset != 0 && owner->current_1FC == entry->route_id) {
            ship = field_index_spawned_object((u32)(route_base + offset));
            if (ship != 0) {
                resource = ship->resource_24;
                active = (u32)__cntlzw(1 - resource->ready_26C) >> 5;
                if (active && ship->state_19 == 1) {
                    resource->handled_1FA = 1;
                    ship->state_19 = 2;
                }
            }
        }
    }

    if (owner->current_1FC == owner->limit_1FE) {
        owner->current_1FC = 0;
        return list->state == 0;
    }

    owner->current_1FC++;
    return 1;
}
