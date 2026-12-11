typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef struct ShipSequenceTaskEntry {
    u32 offset;
    u32 index;
} ShipSequenceTaskEntry;

typedef struct ShipSequenceTaskList {
    s32 count;
    u32 value_04;
    ShipSequenceTaskEntry entries[1];
} ShipSequenceTaskList;

typedef struct ShipSequenceTaskGroup {
    u8 pad_00[0x04];
    u32 value_04;
    u8 pad_08[0x08];
    ShipSequenceTaskList *list_10;
} ShipSequenceTaskGroup;

typedef struct ShipSequenceTaskChild {
    u8 pad_000[0x1C8];
    ShipSequenceTaskGroup *group_1C8;
    void *resource_1CC;
    u8 pad_1D0[0x2C];
    s16 index_1FC;
    u16 limit_1FE;
    u8 pad_200[0x6C];
    u8 payload_26C;
} ShipSequenceTaskChild;

typedef struct ShipSequenceTaskObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    ShipSequenceTaskChild *child_24;
} ShipSequenceTaskObject;

typedef struct ShipSequenceTaskRecordPayload {
    s32 mode_00;
    void *value_04;
} ShipSequenceTaskRecordPayload;

typedef struct ShipSequenceTaskRecord {
    u32 kind_00;
    u32 id_04;
    u32 packed_08;
    ShipSequenceTaskRecordPayload *payload_0C;
} ShipSequenceTaskRecord;

extern ShipSequenceTaskRecord *field_record_find_lowest(s32 kind, u32 id);
extern void script_task_destruct(void *value);
extern void actor_script_state_free(ShipSequenceTaskChild *child);

static inline void initialize_sequence_bounds(ShipSequenceTaskChild *child) {
    ShipSequenceTaskList *list;
    ShipSequenceTaskEntry *entry;
    u32 max;
    s32 limit;
    s32 i;

    max = 0;
    child->index_1FC = 0;
    list = child->group_1C8->list_10;
    entry = list->entries;
    limit = list->count - 1;
    i = 1;
    for (; i < limit; i += 2) {
        if (entry->index > max) {
            max = entry->index;
        }
        entry++;
    }
    child->limit_1FE = max + 1;
}

extern void ship_actor_create_script_state(ShipSequenceTaskObject *);
extern void ship_sequence_start_ships(ShipSequenceTaskChild *);
extern s32 ship_sequence_advance_ships(ShipSequenceTaskChild *, s32);
static inline s32 query_state(ShipSequenceTaskChild *child) {
    ShipSequenceTaskGroup *group;
    ShipSequenceTaskRecord *record;
    ShipSequenceTaskRecordPayload *payload;
    s32 result;
    if (child == 0)
        goto fail;
    group = child->group_1C8;
    if (group == 0)
        goto fail;
    record = field_record_find_lowest(9, group->value_04 & 0xFFFF);
    if (record == 0)
        goto fail;
    payload = record->payload_0C;
    payload->mode_00 = 2;
    result = record->packed_08 >> 16;
    if (result < 3)
        script_task_destruct(payload->value_04);
    return result;
fail:
    return 0;
}
void ship_sequence_task(ShipSequenceTaskObject *object) {
    ShipSequenceTaskObject *self = object;
    ShipSequenceTaskChild *child = self->child_24;
    switch (self->state_19) {
    case 0:
        initialize_sequence_bounds(self->child_24);
        ship_actor_create_script_state(self);
        child->payload_26C = 1;
        self->state_19 = 1;
    case 1: {
        s32 state = query_state(child);
        if (state != 0) {
            switch (state) {
            case 1:
                self->state_19 = 2;
                break;
            case 2:
                ship_sequence_start_ships(child);
                break;
            }
        }
        break;
    }
    case 2:
        if (ship_sequence_advance_ships(child, 0) == 0)
            self->state_19 = 1;
        if (query_state(child) == 2) {
            ship_sequence_start_ships(child);
            self->state_19 = 1;
        }
        break;
    case 3:
    case 0xFE:
        break;
    case 4:
    case 0xFF:
        ship_sequence_start_ships(child);
        actor_script_state_free(child);
        self->flags_18 |= 0x40;
        break;
    }
}
